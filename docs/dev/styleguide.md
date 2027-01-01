<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# FP++ styleguide

> **Draft**

[FP++](../../README.md) · [Testing](testing.md) ·
[Typeclass HOWTO](typeclass-howto.md)

Start with the call a user will write. Give the operation a signature, an
example and a test that agree on its inputs, result and constraints. Follow
the same operation through the [architecture](../architecture.md) when adding
a typeclass, a specialisation or an instance method.

## Names

| Name | Meaning | Example |
| --- | --- | --- |
| `T` | Raw C++ input type | `const char (&)[6]` |
| `A`, `B`, `C` | Value types in a signature | `A -> B` |
| `F`, `G`, `H` | Type constructors | `F<A>` |
| `FA`, `FB`, `FC` | Applied types | `FA` stands for `F<A>` |
| `Fn`, `Gn`, `Hn` | Callable types | `Fn&& f` |
| `FFn`, `FGn`, `GFn` | Contexts containing functions | `FFn` stands for `F<Fn>` |

In `F<A>`, call `A` the **value type** and an instance of `A` a **value**.
Use lowercase for corresponding values, e.g. `a`, `fa`, `f` and `ff`.
Use `L` and `R` for the two branches of `Either<L, R>`.

- Typeclasses take PascalCase nouns, as in `Functor<F>` and `Monad<F>`.
- Use `With...` for typeclass mixins, e.g. `WithFunctor<FA>`.
- Use `Enable...` for optional implementation facilities. Keep
  [`EnableStorage<FA>`](storage.md) with the backends in `fp::internal::storage`.
- Boolean traits use snake_case. Use `is_` for properties such as
  `is_fp_value<A>` and `can_` for capabilities such as `can_pack<T>`.
- `IsFunctor<F>` describes a constructor. `HasMap<FA>` checks an instance
  method. Internal concepts such as `IsArrow<Fn, A>` name type predicates.
- Use lower camel case for operations such as `flatMap`, `zipWith` and
  `andThen`. Keep short mathematical primitives lowercase, e.g. `ap`,
  `fmap`, `pure`, `lift` and `flip`. Preserve existing public spellings
  such as `is_left` and `is_right`.
- Group related laws in a struct named after the typeclass or operation,
  e.g. `FunctorLaws`, `MonadLaws`, `ComposeLaws` and `PipeLaws`.

## Files and namespaces

| Namespace | Responsibility | Example |
| --- | --- | --- |
| `fp` | Public names exposed by the umbrella header | [fp.h](../../fp/fp.h) |
| `fp::data` | Types and aliases | [types.h](../../fp/data/types.h) |
| `fp::core` | Typeclasses and their specialisations | [functor.h](../../fp/core/functor.h) |
| `fp::kernel::ctor` | Value constructors | [string.h](../../fp/kernel/ctor/string.h) |
| `fp::kernel::ops` | Free operations | [fmap.h](../../fp/kernel/ops/fmap.h) |
| `fp::kernel::traits` | Capability checks | [is_functor.h](../../fp/kernel/traits/is_functor.h) |
| `fp::kernel::mixins` | Typeclass mixins | [with_functor.h](../../fp/kernel/mixins/with_functor.h) |
| `fp::syntax` | Opt-in operators | [pipe_op.h](../../fp/syntax/pipe_op.h) |
| `fp::internal::meta` | Compile-time type machinery | [meta.h](../../fp/internal/meta/meta.h) |
| `fp::internal::meta::pointer` | Data and smart pointer recognition | [pointer.h](../../fp/internal/meta/pointer.h) |
| `fp::internal::meta::product` | Tuple and pair recognition | [product.h](../../fp/internal/meta/product.h) |
| `fp::internal::meta::string` | C string and string view recognition | [string.h](../../fp/internal/meta/string.h) |
| `fp::internal::pack` | Value conversion | [pack.h](../../fp/internal/pack.h) |
| `fp::internal::storage` | Storage and ownership | [storage.h](../../fp/internal/storage/storage.h) |
| `fp::laws` | Reusable laws for tests | [laws.h](../../fp/laws/laws.h) |

Keep concrete instances next to the data type where practical. For example,
[either.h](../../fp/data/either.h) defines `Either` in `fp::data`, its free
factories in `fp::kernel::ops` and its specialisations in `fp::core`.

Use `#include <fp/fp.h>` in client programs and tests. The
[umbrella header](../../fp/fp.h) exposes data types, value constructors
and free operations in `fp` along with `fp::cast` and `fp::pack`. Specialise
typeclasses in `fp::core`. Import operators explicitly from `fp::syntax`.
Qualify mixins and traits or import only the names needed.

Keep only the copyright notice in file headers. The terms of use live
in [LICENSE](../../LICENSE).

Inside the library, include the headers a definition relies on. Add new
headers to the appropriate group header. Keep the include guard,
`#pragma once` and direct-include check consistent with neighbouring headers.
The umbrella controls `__FP_INTERNAL_INCLUDES`. The test target controls
`FP_PLUS_PLUS_TESTING`.

Use named implementation namespaces in headers. Reserve anonymous
namespaces for translation-unit-local declarations in `.cpp` files. Avoid
global `using namespace` directives in headers. Public examples should use
the API and leave implementation names private.

Put private helpers in the owning namespace's `__internal` namespace.
Use the `__` prefix and snake_case, as in `__can_pack_product`. Expose only
the public operation in `fp`.

Keep predicates and concepts in `meta`. Define type mappings in
[cast.h](../../fp/internal/meta/cast.h) and use constrained overloads for
the corresponding [value conversions](../../fp/internal/pack.h).

## Signatures and comments

Give each function or operation a searchable one-line `@sig` comment.
Place it close to the declaration. For example, these operations accept
a curried function and differ in what they do with it.

```cpp
// @sig: map2 :: Apply F => (A -> B -> C) -> F<A> -> F<B> -> F<C>
// @sig: flip :: (A -> B -> C) -> B -> A -> C
```

Use `::` to separate a name from its type, `=>` for requirements, and
`->` for the functional signature. Arrows associate to the right.
Parentheses group a function passed as a value. Document actual C++ calls
alongside the signatures in [operations](../operations.md). For example,
`map2(f)(fa)(fb)` takes three calls and `dollar(f, a)` takes one.
Group arguments passed together to an instance with a comma, as in
`map :: (A -> B, F<A>) -> F<cast<B>>`.

Use `// @cast` for deduction rules and `// @fail` for expected diagnostics.
Use `//` for short comments and `/* ... */` for longer explanations.
Explain a non-obvious decision, lifetime or precondition. Let the signature
and a working test show the ordinary case.

## Free functions, typeclasses and mixins

Make the free operation the point of entry. Require the weakest
[typeclass](../type-system.md#hierarchy) that suffices. Follow the
[`Id` rule for defaults](../type-system.md#id-as-the-reference-for-defaults).

1. **Validate arguments in `kernel::ops`.** Check each argument as soon as
   its type and the required capabilities are known. Use a trailing
   `requires` on the inner lambda when the context determines the input type.
   Keep only [instance prerequisites](../type-system.md#instances-and-storage)
   in `core`, e.g. `Pointed` and `Copointed` for the default functor.
2. **Curry only in `kernel::ops`.** Capture the function once. Pass all
   arguments together to the instance. For example,
   [`fmap(f)(fa)`](../architecture.md#follow-one-call) calls
   `Functor<F>::map(f, fa)`.
3. Build derivatives from existing operations. For example,
   [map2](../../fp/kernel/ops/map2.h) computes `ap(fmap(f)(fa))(fb)`.
   The two calls check their respective arrows as each input becomes
   available. Avoid repeating their constraints in the derivative.
4. Implement methods as thin delegates to free functions. A CRTP mixin
   takes the concrete `FA` and passes `static_cast<const FA&>(*this)` to
   the operation. The compiler resolves the base and the call statically.
   The method needs no virtual dispatch or separate runtime object.
   The operation itself can still allocate, copy or invoke a callback.

Keep the capability checks precise. `HasMap<FA>` tests a particular
`.map` expression. The [WithFunctor mixin](../../fp/kernel/mixins/with_functor.h)
also supplies `.as`, `.discard` and `.fproduct`. A user-defined type can
provide just `.map`. Avoid adding redundant `Has*` traits for each derived
method or assuming that every type satisfying `HasMap` uses this mixin.

## Traits, concepts and overloads

**Use predicates for values and concepts for constraints.** Use boolean
predicates in `if constexpr`, `static_assert`, boolean expressions and
boolean template arguments. Use concepts to constrain template parameters,
in `requires` clauses and in nested and compound requirements.

| Context | Example |
| --- | --- |
| Branch | `if constexpr (string::is_c_str<T>)` |
| Assertion | `static_assert(std::is_same_v<decltype(x), String>);` |
| Template parameter | `template <string::IsCStr T>` |
| Constraint | `requires string::IsCStr<T>` |
| Result requirement | `{ f(x) } -> std::same_as<String>;` |

**One predicate, one concept.** Define a boolean predicate once as an
`inline constexpr bool` variable template. Give it a matching concept
that names the predicate directly.

**Combined predicates, combined concepts.** Mirror `&&`, `||` and their
grouping using the constituent concepts. Here is the pattern from
[array.h](../../fp/internal/meta/array.h).

```cpp
#include <fp/fp.h>

using fp::internal::meta::array::is_fixed_array;
using fp::internal::meta::array::is_init_list;

template <typename A>
concept IsFixedArray = is_fixed_array<A>;

template <typename A>
concept IsInitList = is_init_list<A>;

template <typename A>
inline constexpr bool is_array_like = is_fixed_array<A> || is_init_list<A>;

template <typename A>
concept IsArrayLike = IsFixedArray<A> || IsInitList<A>;

static_assert(is_array_like<int[3]>);
static_assert(!is_array_like<int*>);
```

The compiler can recognise the shared constraints when ranking overloads.
Defining `IsArrayLike = is_array_like<A>` would hide the disjunction behind
a single atomic constraint. Equal truth values alone cannot establish the
ordering. The [array tests](../../test/src/internal/meta/array.cpp) check both
trait agreement and selection of the more specific overload.

Use named witnesses when a `requires` expression needs a representative
callable. The `unit_to_string` witness in
[is_monad.h](../../fp/kernel/traits/is_monad.h) checks a change of value type.
Keep implementation helpers private and test their observable effect.

## Arguments, arrows and exact types

- Take input containers by `const&`. In free operations, accept callables as
  forwarding references and use `std::forward` when passing them on or
  capturing by value. A returned function must keep its captures alive.
- Use the value type `A` when it is in scope. Otherwise select
  `type_arg<FA>` for a unary type or a one-based position such as
  `type_arg<Either<L, A>, 2>`. Check the unwrapped callable against that
  value type.
- Invoke [arrows](../meta-tools.md#arrow) as const lvalues with `const A&`.
  `IsArrow<Fn, A>` rejects `void`. `arrow_result<Fn, A>` preserves the
  exact result, including references. `IsSparrow<Fn, A, B>` checks
  `A -> B -> C` one arrow at a time.
- Direct application through `dollar` preserves the value categories of
  both the function and its argument. `pipe` and `compose` forward their input.
- Write curried binary functions with nested lambdas, as in
  [the map2 tests](../../test/src/kernel/ops/map2.cpp). Capture the first
  argument by value if the second call can outlive it.
- Keep extraction of type arguments and substitution exact. For an
  ordinary unary template, `rebind<F<int>, int[3]>` gives `F<int[3]>`.
  Request `cast<int[3]>` explicitly when the boundary calls for an
  `Array<int, 3>`. See [meta tools](../meta-tools.md) and the
  [value system](../value-system.md).

## Tests as documentation

Write each test so that its name, input, operation and expected result
teach one rule. Show both the resulting type and value when either could
surprise a reader. Use the [smallest relevant fixture](testing.md#choose-a-fixture).

In tests and examples, name the function returned by
[partial application](testing.md#write-a-test-that-teaches). Show how to
compose or reuse it. Supply the input when the computation is ready.

Exercise laws through the public free operations. Keep the property about
the law and test capability checks separately. See [testing](testing.md)
for examples, compile-failure diagnostics and test registration.

## Formatting and checks

[.editorconfig](../../.editorconfig) specifies UTF-8, LF, four spaces,
an 80-column target and a final newline. Use
[.clang-format](../../.clang-format) for C++ layout. It uses two-space
continuation indents and puts template declarations on their own lines.

See [Format and check](build.md#format-and-check) for the CMake targets.
After formatting, check that each `@fail` marker is still on the line the
compiler diagnoses.
