<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Meta tools

> **Draft**

[FP++](../README.md) · [Architecture](architecture.md) ·
[Type system](type-system.md) · [Operations](operations.md)

When you write `fmap(f)(fa)`, what argument will `f` receive? What
exactly will it return? Which type can hold that result? FP++ answers
these questions separately. Keeping the answers separate lets an
operation inspect a type without silently changing it.

## Namespaces and examples

[meta.h](../fp/internal/meta/meta.h) includes all the tool headers.
`rebind`, `IsSameF`, `NonVolatile` and `cast` live directly in
`fp::internal::meta`.
The other tools live in `meta::applied`, `meta::array`, `meta::arrow`,
`meta::forward`, `meta::kleisli` and `meta::string`. The
[umbrella header](../fp/fp.h) exposes only `cast` from this group as `fp::cast`.

The examples below form one translation unit. Put the remaining blocks
after this one. All assertions are checked at compile time.

```cpp
#include <fp/fp.h>

#include <concepts>
#include <initializer_list>

namespace meta = fp::internal::meta;

template <typename A>
struct F {};

template <typename A, typename B = int>
struct Pair {};
```

## Applied types

[applied.h](../fp/internal/meta/applied.h) ·
[Examples](../test/src/internal/meta/applied.cpp) ·
[Rejected calls](../test/failure/internal/meta/applied)

`applied_arity<FA>` counts the outer type arguments after removing the
outer cv/ref qualifiers. A general type-only template counts defaulted
arguments too. Nested types each occupy one position. Plain types and
empty argument packs have arity zero.

- `is_applied<FA>` checks for positive arity.
- `is_unary_applied<FA>` and `is_binary_applied<FA>` check for one or two.
- `type_arg<FA, N>` selects an exact argument, counting from **one**.
  Only a unary application permits `type_arg<FA>`. Invalid positions
  fail the alias constraint.

```cpp
static_assert(meta::applied::is_applied<F<int>>);
static_assert(meta::applied::is_binary_applied<Pair<double>>);
static_assert(meta::applied::applied_arity<fp::Tuple<>> == 0);
static_assert(meta::applied::applied_arity<fp::String> == 0);
static_assert(meta::applied::is_unary_applied<fp::Vector<int>>);
static_assert(std::same_as<meta::applied::type_arg<Pair<double>, 2>, int>);
static_assert(std::same_as<meta::applied::type_arg<const F<const int&>&>,
                           const int&>);
static_assert(std::same_as<meta::applied::type_arg<fp::Matrix<int, 2, 3>>,
                           fp::Array<int, 3>>);
```

`String` is atomic. `Vector<A>` and `Array<A, N>` expose only `A`. The
allocator and extent stay outside this argument list. These rules use
specialisations for the aliases in [types.h](../fp/data/types.h), so the
equivalent standard-library spellings behave identically.

[`WithPure`](../fp/kernel/mixins/with_pure.h) and both storage backends
need the single argument. [`fmap`](../fp/kernel/ops/fmap.h) and
[`ap`](../fp/kernel/ops/ap.h) explicitly select the last argument to
handle both `F<A>` and `Either<L, A>`. The binary predicate describes
shape. A binary shape alone implies no typeclass instance.

### Matching a constructor

`is_application_of<F, T>` and `IsApplicationOf<F, T>` check whether the
compiler can deduce `A` by matching `T` against `F<A>`. The predicate
removes outer cv/ref qualifiers from `T` and uses `std::type_identity`
to match types without constructing or converting a value.

An alias can fix an argument in any position. Here the first argument
can vary and the second must be exactly `Unit`.

```cpp
template <typename A>
using WithUnit = Pair<A, fp::Unit>;

static_assert(meta::applied::is_application_of<WithUnit,
                                               const Pair<int, fp::Unit>&>);
static_assert(!meta::applied::IsApplicationOf<WithUnit, Pair<int, bool>>);
static_assert(meta::applied::IsApplicationOf<fp::Tuple, fp::Tuple<int>>);
static_assert(!meta::applied::IsApplicationOf<fp::Tuple,
                                              fp::Tuple<int, double>>);
```

Both tuples share an outer constructor, so [`IsSameF`](#rebind) accepts
the pair. Only the first matches the single argument in `Tuple<A>`.

## Rebind

[rebind.h](../fp/internal/meta/rebind.h) ·
[Examples and laws](../test/src/internal/meta/rebind.cpp) ·
[Rejected calls](../test/failure/internal/meta/rebind)

`rebind<FA, Bs...>` uses the constructor of `FA` with **exactly** the
supplied replacements. Its source must have positive arity. Replace
every argument in order, even if one of them is staying the same.
`Array` keeps its extent and `Vector` uses the allocator for its new
element type.

```cpp
using Raw = meta::rebind<F<int>, int[3]>;
using Stored = meta::rebind<F<int>, fp::cast<int[3]>>;
static_assert(std::same_as<Raw, F<int[3]>>);
static_assert(std::same_as<Stored, F<fp::Array<int, 3>>>);
static_assert(std::same_as<meta::rebind<fp::Array<int, 4>, double>,
                           fp::Array<double, 4>>);
static_assert(std::same_as<meta::rebind<Pair<int, char>, long, char>,
                           Pair<long, char>>);
```

`is_same_f<FA, FB>` and its concept `IsSameF` compare outer constructors.
They ignore outer cv/ref qualifiers and the type arguments. Two
applications of a variadic constructor may even have different arities.
The extent distinguishes array constructors. `String` has no constructor
for this purpose.

```cpp
static_assert(meta::IsSameF<const F<int>&, F<double>>);
static_assert(meta::IsSameF<Pair<int, char>, Pair<float, long>>);
static_assert(meta::IsSameF<fp::Tuple<int>, fp::Tuple<int, double>>);
static_assert(!meta::IsSameF<fp::Array<int, 2>, fp::Array<int, 3>>);
static_assert(!meta::IsSameF<fp::String, fp::String>);
```

[`HasMap`](../fp/kernel/traits/is_functor.h) computes its expected
method result by passing an already normalised type to `rebind`.
[`HasAp`](../fp/kernel/traits/is_applicative.h) uses it to construct a
function context for its method probe.

## Arrow

[arrow.h](../fp/internal/meta/arrow.h) ·
[Examples](../test/src/internal/meta/arrow.cpp)

`is_arrow<Fn, A>` and `IsArrow<Fn, A>` model invocation of
`std::decay_t<Fn>` with `const A&` and reject a `void` result.
`arrow_result<Fn, A>` preserves the exact result, including references.
Supply the actual payload type as `A`. Applying `cast` here could change
which overload the compiler selects.

```cpp
using Read = const int& (*)(const int&);
using Ignore = void (*)(int);
static_assert(meta::arrow::IsArrow<Read, int>);
static_assert(std::same_as<meta::arrow::arrow_result<Read, int>, const int&>);
static_assert(!meta::arrow::IsArrow<Ignore, int>);

using Add = decltype([](int a) { return [a](int b) { return a + b; }; });
static_assert(meta::arrow::IsSparrow<Add, int, int>);
static_assert(!meta::arrow::IsSparrow<int (*)(int, int), int, int>);
```

`is_sparrow<Fn, A, B>` and `IsSparrow` check a curried function
`A -> B -> C` by checking two arrows in sequence. [`map2`](../fp/kernel/ops/map2.h)
gets the two checks through `fmap` and `ap` as each argument arrives.
It does not directly require `IsSparrow`.

[`Either::fold`](../fp/data/either.h) compares both exact results.
The [default functor](../fp/core/functor.h) normalises the result for
storage. [`dollar`](../fp/kernel/ops/dollar.h) instead checks direct
invocation with the actual argument and function categories.

**Boundary.** A function callable only as an rvalue can satisfy `IsArrow`.
The generic functor invokes its captured function as a const lvalue. Use
a const-callable function for that path.

## Kleisli

[kleisli.h](../fp/internal/meta/kleisli.h) ·
[Examples](../test/src/internal/meta/kleisli.cpp)

`is_kleisli_arrow<F, Fn, A>` and `IsKleisliArrow` recognise a function
of shape `A -> F<B>`. The function must accept `const A&`, and the
compiler must be able to deduce `B` by matching the result against
`F<B>`. The check never forms `F<A>`.

`IsKleisliArrow` combines [`IsArrow`](#arrow) with
[`IsApplicationOf`](#matching-a-constructor) on the arrow's result.
Naming both constraints lets overload resolution prefer the Kleisli
overload over one that requires only `IsArrow`. If the callable has no
valid arrow result, the boolean trait returns `false`.

```cpp
using Next = F<double> (*)(int);
using Other = fp::Vector<double> (*)(int);
static_assert(meta::kleisli::IsKleisliArrow<F, Next, int>);
static_assert(!meta::kleisli::IsKleisliArrow<F, Other, int>);
```

For example, a function can take a `double` and return an integer
context even though that context cannot hold a `double`.

```cpp
template <std::integral T>
struct Integer {};

using Round = Integer<int> (*)(double);
static_assert(meta::kleisli::IsKleisliArrow<Integer, Round, double>);
```

[`flatMap`](../fp/kernel/ops/flatMap.h) checks the supplied function.
[`IsMonad`](../fp/kernel/traits/is_monad.h) probes a function from
`Unit` to `F<String>`. An alias can fix one argument of a binary
template. In the following example only the right type may change.

```cpp
template <typename A>
using Result = fp::Either<fp::String, A>;

using KeepsError = fp::Either<fp::String, double> (*)(int);
using ChangesError = fp::Either<bool, double> (*)(int);
static_assert(meta::kleisli::IsKleisliArrow<Result, KeepsError, int>);
static_assert(!meta::kleisli::IsKleisliArrow<Result, ChangesError, int>);
```

Both results have outer constructor `Either`, but only the first matches
`Result<double>`. This enforces the [branch type rule](operations.md#which-branch-can-change-type).
The free [`flatMap` operation](operations.md#sequencing) still accepts
unary constructors only. It cannot sequence `Either` values.

## Array

[array.h](../fp/internal/meta/array.h) ·
[Examples](../test/src/internal/meta/array.cpp)

The predicates remove outer cv/ref qualifiers without decaying arrays.

| Predicate and concept            | Meaning                                                              |
| -------------------------------- | -------------------------------------------------------------------- |
| `is_fixed_array`, `IsFixedArray` | A bounded native array or `std::array`.                              |
| `is_init_list`, `IsInitList`     | A `std::initializer_list`.                                           |
| `is_array_like`, `IsArrayLike`   | Either of the above, expressed as a disjunction of the two concepts. |

```cpp
static_assert(meta::array::IsFixedArray<const int (&)[3]>);
static_assert(meta::array::IsInitList<std::initializer_list<int>>);
static_assert(meta::array::IsArrayLike<fp::Array<int, 3>>);
static_assert(!meta::array::IsArrayLike<fp::Vector<int>>);
static_assert(!meta::array::IsFixedArray<int[]>);
```

[`Box`](../fp/internal/storage/box.h) and
[the free conversions](../fp/kernel/ops/arrays.h) use the individual
predicates to distinguish fixed and dynamic inputs. The combined concept
preserves the structure of its alternatives for overload resolution.
See the [styleguide](styleguide.md) for the composition rule.

## String

[string.h](../fp/internal/meta/string.h) ·
[Examples](../test/src/internal/meta/string.cpp)

`meta::string::is_c_str` and `IsCStr` check whether decay gives
`char*` or `const char*`. Character buffers can therefore satisfy both the
fixed-array and C-string predicates. Box deduction gives text precedence.
The element conversion in `toArray` and `toVector` also recognises text.

```cpp
static_assert(meta::string::IsCStr<const char (&)[6]>);
static_assert(meta::array::IsFixedArray<const char (&)[6]>);
static_assert(!meta::string::IsCStr<fp::Array<char, 6>>);
static_assert(!meta::string::IsCStr<char**>);
```

## NonVolatile

[volatile.h](../fp/internal/meta/volatile.h) ·
[Examples](../test/src/internal/meta/volatile.cpp) ·
[Rejected inputs](../test/failure/internal/storage/box)

`is_non_volatile<A>` and `NonVolatile<A>` check the referred type before
deduction can discard qualifiers. [Box](storage.md#box-deduction-and-construction)
uses this check to reject [volatile inputs](type-system.md#volatile-inputs).
The array and string predicates still classify the input independently.

```cpp
static_assert(meta::NonVolatile<const int&>);
static_assert(!meta::NonVolatile<int* volatile&>);
static_assert(!meta::NonVolatile<fp::Array<volatile int*, 2>>);
static_assert(meta::NonVolatile<fp::Shared<volatile int>>);
```

## Forwarding

[forward.h](../fp/internal/meta/forward.h) ·
[Examples](../test/src/kernel/ops/pure.cpp) ·
[Rejected inputs](../test/failure/kernel/mixins/with_pure)

`meta::forward::CanForwardTo<T, A>` checks that both types are non-volatile
and that `T&&` converts implicitly to `A`. `meta::forward::to<A>(x)` preserves
the argument's type and value category so that storage can
[construct the payload in place](storage.md#constructing-a-fresh-payload).

## Cast

[cast.h](../fp/internal/meta/cast.h) ·
[Examples](../test/src/internal/meta/cast.cpp) ·
[Mapping reference](type-system.md#cast-reference)

`cast<A>` takes one type and asks which `kind` a box would deduce from
a value of that type. No object is constructed. The default argument is
`void`, so `cast<>`, `cast<void>` and cv-qualified forms of `void` all
give `Nothing`. To group values, pass a single tuple type.

```cpp
static_assert(std::same_as<fp::cast<>, fp::Nothing>);
static_assert(std::same_as<fp::cast<void>, fp::Nothing>);
static_assert(std::same_as<fp::cast<const char*>, fp::String>);
static_assert(std::same_as<fp::cast<int[3]>, fp::Array<int, 3>>);
int main() {}
```

[`pure`](../fp/kernel/ops/pure.h), the generic functor, `HasMap` and
the [Either factories and instances](../fp/data/either.h) use this
normalisation. Successful deduction alone cannot establish that a
constructor body can copy or move a value. See [storage](storage.md).

## Where the tools meet

For `fmap(classify)(reading)` in the [README](../README.md), the compiler
finds the payload `int` with `type_arg`, verifies `IsArrow` and obtains
`const char*` from `arrow_result`. The selected instance asks `cast` for
the stored result type. Box deduction recognises the C string, and
`Reading<String>::pure` chooses shared storage. The method probe
`HasMap` independently checks that the result agrees with
`rebind<Reading<int>, String>`.
