<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Architecture

> **Draft**

[FP++](../README.md) · [Type system](type-system.md) ·
[Operations](operations.md) · [Typeclass HOWTO](dev/typeclass-howto.md)

## Free functions are the centre

`fmap(classify)` captures the function. Supplying the context in
`fmap(classify)(fa)` selects the [instance](type-system.md).
The same pipeline accepts `Reading<int>` and `Either<String, int>`.

```mermaid
flowchart TD
    call["fmap(f)(fa)"] --> op["Free operation · fmap"]
    method["fa.map(f)"] --> op
    derived["as(b)(fa)"] --> op
    op -->|"checks"| checks["IsFunctor, type_arg, IsArrow"]
    op -->|"dispatches to"| tc["Functor&lt;F&gt;::map"]
    tc --> generic["Default unary implementation"]
    tc --> specific["Either specialization"]
    generic --> result["Choose result type with cast"]
    specific --> result
    result --> make["Construct the result"]
    make --> lift["Lift the value with WithPure"]
    lift --> storage["Store it in the selected backend"]
```

The diagram traces two implementations shipped with FP++. A custom instance can
provide its own construction and storage.

## From a type to a stored value

| Component | Responsibility |
| --- | --- |
| [`CanAccept<T>`](../fp/internal/meta/acceptable.h) | Check the input type and the declared types of its elements and fields. |
| [`cast<T>`](../fp/internal/meta/cast.h) | Determine the FP++ type of an input. |
| [`CanPack<T>`](../fp/internal/meta/packing.h) | Check whether this argument can construct the result. |
| [`pack(x)`](../fp/internal/pack.h) | Produce a value of that type. |
| [`WithPure<FA>`](../fp/kernel/mixins/with_pure.h) | Lift a value into `F<A>` and provide access through `extract`. |
| [`Backend<A>`](../fp/internal/storage/backend.h) | Select the storage class for `A` at compile time. |
| [`StorageStack` and `StorageBox`](dev/storage.md) | Own the payload and implement copying and access. |

For example, `cast<const char*>` is `String`, `pack("north")` produces
a `String`, and `pure<Reading>("north")` produces a `Reading<String>`.
The caller can pass the literal directly. For an existing `String`,
the library can construct the stored value directly from the argument.
The [move-only example](meta-tools.md#accepting-an-input) follows the
same steps for a pair whose first field can only be moved.

## Follow one call

Take the [README program](../README.md#one-computation-three-ways) and stop
after the first transformation.

```cpp
auto reading = fp::pure<Reading>(-3);
auto classify = [](int c) { return c <= 0 ? "freezing" : "above freezing"; };

auto status = reading.map(classify);
static_assert(std::is_same_v<decltype(status), Reading<fp::String>>);
```

1. **Choose the input type.** [`pure<Reading>`](../fp/kernel/ops/pure.h) deduces
   `int`, computes `cast<int>` and calls `Reading<int>::pure`.
   `Backend<int>` selects inline storage for the fundamental payload.
2. **Enter through the method.**
   [`WithFunctor`](../fp/kernel/mixins/with_functor.h) obtains a
   `const Reading<int>&` and delegates to `fmap(classify)(reading)`. Calling the
   free operation directly starts at the next step.
3. **Check the operation.** [`fmap`](../fp/kernel/ops/fmap.h) captures the
   function. On application it deduces `Reading`, selects its last type argument
   with `type_arg` and `applied_arity`, and checks `IsArrow<Fn, int>` and
   `IsFunctor<Reading>`.
4. **Dispatch.** The compiler selects
   [`Functor<Reading>::map`](../fp/core/functor.h), the default unary
   implementation. It extracts the stored `int` and invokes `classify`.
5. **Choose the output type.** `arrow_result` preserves the exact C++ result,
   `const char*`. The type rule `cast<const char*>` gives `String`.
   This step creates no string.
6. **Construct the output.** `Reading<String>::pure` receives the actual
   character pointer. `pack` copies its characters into a `String`.
   `WithPure` lifts it into a `Reading<String>`. Its backend, `StorageBox`,
   shares the stored string across copies of the reading.

Steps 3 and 5 describe compile-time decisions. Invocation and construction do
real work when the expression runs. The input remains a `Reading<int>`.

### Where the pieces meet

Free functions connect the type checks to the selected implementation.

| Entry point                                    | At the public boundary                                                        | In the selected implementation                                           |
| ---------------------------------------------- | ----------------------------------------------------------------------------- | ------------------------------------------------------------------------ |
| [`pure<F>(x)`](../fp/kernel/ops/pure.h)        | Chooses `F<cast<T>>` and checks `HasPure`.                                    | The selected `F<A>::pure` constructs the value.                          |
| [`fmap(f)(fa)`](../fp/kernel/ops/fmap.h)       | Identifies the payload and checks the arrow and functor.                      | The instance maps, selects the result type and constructs it.            |
| [`ap(ff)(fa)`](../fp/kernel/ops/ap.h)          | Checks the wrapped function against the payload and verifies the static call. | `Apply<F>::ap` combines the contexts according to their semantics.       |
| [`flatMap(f)(fa)`](../fp/kernel/ops/flatMap.h) | Checks the unary constructor and the [Kleisli arrow](meta-tools.md#kleisli).  | `Monad<F>::flatMap` returns the context produced by the function.        |
| [`extract(fa)`](../fp/kernel/ops/extract.h)    | Checks the extraction contract.                                               | Returns `const A&` to the stored value.                                  |

See [typeclass requirements](type-system.md#hierarchy) and
[derived operations](operations.md#applying-and-combining).

## Mixins and the cost of method syntax

[Method mixins](type-system.md#concepts-and-mixins) use the curiously
recurring template pattern (CRTP). `WithFunctor<Reading<A>>` knows its
derived type at compile time. Its `.map(f)` method reduces to

```cpp
return fp::fmap(std::forward<Fn>(f))(static_cast<const FA&>(*this));
```

The cast recovers a reference to the derived object without copying
the payload. This is **compile-time inheritance with zero runtime dispatch
overhead**. The function and result construction still have their usual costs.

With Apple Clang 21 on arm64 at `-O2`, `extract(r.map(inc))` and
`extract(fmap(inc)(r))` for an integer reading compiled to the same three
instructions. Load the value, add one, return.

## Same operation, different instance

The same `fmap(classify)` also accepts `Either<String, int>`. Its final argument
is still `int`, but [`Functor<Either>`](../fp/data/either.h) preserves the left
type and changes the right type to `String`.

- A Right invokes `classify` and constructs a Right.
- A Left skips `classify` and copies its active branch into the retyped result.
  A boxed error keeps its shared storage.

Both paths produce `Either<String, String>`. The branch is selected at runtime.
`Either` has no `.map` method and needs no such method to participate in a
pipeline. See [error handling](user-manual.md#either).

## Finding the implementation

Include [`<fp/fp.h>`](../fp/fp.h). It brings `core`, `data`, `kernel::ctor` and
`kernel::ops` into `fp` and exposes `fp::cast` and `fp::pack`. Operators are
opt-in through `fp::syntax`. Traits and mixins retain their namespaces.

| Question                      | Where to look                                                                       |
| ----------------------------- | ----------------------------------------------------------------------------------- |
| What can I call?              | [Operations](operations.md) and [operator tests](../test/src/syntax/operators.cpp)  |
| How is the call checked?      | [Traits](../fp/kernel/traits) and [meta tools](meta-tools.md)                       |
| Which instance does the work? | [Core](../fp/core) for defaults and [data](../fp/data) for concrete specializations |
| What does the value become?   | [Value system](value-system.md) and [storage](dev/storage.md)                             |
| How do I add behaviour?       | [Typeclass HOWTO](dev/typeclass-howto.md) and [testing](dev/testing.md)                     |

The [type rules](../fp/internal/meta/cast.h) are independent of value
construction and storage. Each [`pack` overload](../fp/internal/pack.h)
declares `cast<T>` as its return type. [`string`](../fp/kernel/ctor/string.h)
and the [collection helpers](../fp/kernel/ops/arrays.h) reuse these
conversions. See
[where the tools meet](meta-tools.md#where-the-tools-meet).
