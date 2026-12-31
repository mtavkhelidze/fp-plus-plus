<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Meta tools

**TMP for mortals**

> **Draft**

[Value system](value-system.md) · [Type system](type-system.md) ·
[Operations](operations.md)

FP++ uses template metaprogramming (TMP) to answer three questions.

| Question | Tools |
| --- | --- |
| What type is inside `F<A>`? | [Applied types](#applied-types), [rebind](#rebind) |
| Can I call `f` with `A`? What does it return? | [Arrow](#arrow), [Kleisli](#kleisli) |
| Can I keep this input? What will it become? | [Acceptance](#accepting-an-input), [cast](#cast), [packing](#packing) |

## Namespaces and examples

[meta.h](../fp/internal/meta/meta.h) includes all the tool headers.
`rebind`, `IsSameF`, `NonVolatile`, `CanAccept`, `cast`, `IsFPValue`,
`NeedsPacking` and `CanPack` live directly in `fp::internal::meta`.
The other tools live in `meta::applied`, `meta::array`, `meta::arrow`,
`meta::kleisli`, `meta::pointer`, `meta::product` and `meta::string`. The
[umbrella header](../fp/fp.h) exposes only `cast` from this group as `fp::cast`.

The examples below form one translation unit. Put the remaining blocks
after this one. The last block defines `main`.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <concepts>
#include <initializer_list>
#include <memory>
#include <string_view>
#include <type_traits>
#include <utility>

namespace meta = fp::internal::meta;

template <typename A>
struct F {};

template <typename A, typename B = int>
struct Binary {};
```

## Applied types

[applied.h](../fp/internal/meta/applied.h) ·
[Examples](../test/src/internal/meta/applied.cpp) ·
[Rejected calls](../test/failure/internal/meta/applied)

`applied_arity<FA>` counts the outer type arguments after removing the
outer cv/ref qualifiers. A general type-only template counts defaulted
arguments too. Nested types each occupy one position. Plain types and
empty argument packs have arity zero.

- `is_applied<FA>` checks for positive arity. Use `IsApplied` in constraints.
- `is_unary_applied<FA>` and `is_binary_applied<FA>` check for one or two.
  Their concepts are `IsUnaryApplied` and `IsBinaryApplied`.
- `type_arg<FA, N>` selects an exact argument, counting from **one**.
  Only a unary application permits `type_arg<FA>`. Invalid positions
  fail the alias constraint.

```cpp
static_assert(meta::applied::is_applied<F<int>>);
static_assert(meta::applied::is_binary_applied<Binary<double>>);
static_assert(meta::applied::applied_arity<fp::Tuple<>> == 0);
static_assert(meta::applied::applied_arity<fp::String> == 0);
static_assert(meta::applied::is_unary_applied<fp::Vector<int>>);
static_assert(std::is_same_v<meta::applied::type_arg<Binary<double>, 2>, int>);
static_assert(std::is_same_v<meta::applied::type_arg<const F<const int&>&>,
                           const int&>);
static_assert(std::is_same_v<meta::applied::type_arg<fp::Matrix<int, 2, 3>>,
                           fp::Array<int, 3>>);
```

`String` is atomic. `Vector<A>` and `Array<A, N>` expose only `A`. The
allocator and extent stay outside this argument list. These rules use
specialisations for the aliases in [types.h](../fp/data/types.h), so the
equivalent standard-library spellings behave identically.

[`WithPure`](../fp/kernel/mixins/with_pure.h) passes the single argument
to [`Backend`](../fp/internal/storage/backend.h).
[`fmap`](../fp/kernel/ops/fmap.h) and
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
using WithUnit = Binary<A, fp::Unit>;

static_assert(meta::applied::is_application_of<WithUnit,
                                               const Binary<int, fp::Unit>&>);
static_assert(!meta::applied::is_application_of<WithUnit, Binary<int, bool>>);
static_assert(meta::applied::is_application_of<fp::Tuple, fp::Tuple<int>>);
static_assert(!meta::applied::is_application_of<fp::Tuple,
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
static_assert(std::is_same_v<Raw, F<int[3]>>);
static_assert(std::is_same_v<Stored, F<fp::Array<int, 3>>>);
static_assert(std::is_same_v<meta::rebind<fp::Array<int, 4>, double>,
                           fp::Array<double, 4>>);
static_assert(std::is_same_v<meta::rebind<Binary<int, char>, long, char>,
                           Binary<long, char>>);
```

`is_same_f<FA, FB>` and its concept `IsSameF` compare outer constructors.
They ignore outer cv/ref qualifiers and the type arguments. Two
applications of a variadic constructor may even have different arities.
The extent distinguishes array constructors. `String` has no constructor
for this purpose.

```cpp
static_assert(meta::is_same_f<const F<int>&, F<double>>);
static_assert(meta::is_same_f<Binary<int, char>, Binary<float, long>>);
static_assert(meta::is_same_f<fp::Tuple<int>, fp::Tuple<int, double>>);
static_assert(!meta::is_same_f<fp::Array<int, 2>, fp::Array<int, 3>>);
static_assert(!meta::is_same_f<fp::String, fp::String>);
```

[`HasMap`](../fp/kernel/traits/is_functor.h) computes its expected
method result by passing an already normalised type to `rebind`.
[`HasAp`](../fp/kernel/traits/is_apply.h) uses it to construct a
function context for its method probe.

## Arrow

[arrow.h](../fp/internal/meta/arrow.h) ·
[Examples](../test/src/internal/meta/arrow.cpp)

An arrow `A -> B` must be callable through a const reference to the
function. `is_arrow<Fn, A>` and `IsArrow<Fn, A>` check that
`const std::decay_t<Fn>&` accepts `const A&` and returns a non-void result.
`arrow_result<Fn, A>` preserves the exact result, including references.
Supply the actual value type as `A`. Applying `cast` here could change
which overload the compiler selects.

```cpp
using Read = const int& (*)(const int&);
using Ignore = void (*)(int);
static_assert(meta::arrow::is_arrow<Read, int>);
static_assert(std::is_same_v<meta::arrow::arrow_result<Read, int>, const int&>);
static_assert(!meta::arrow::is_arrow<Ignore, int>);

auto counter = [n = 0](fp::Unit) mutable { return ++n; };
static_assert(!meta::arrow::is_arrow<decltype(counter), fp::Unit>);

using Add = decltype([](int a) { return [a](int b) { return a + b; }; });
static_assert(meta::arrow::is_sparrow<Add, int, int>);
static_assert(!meta::arrow::is_sparrow<int (*)(int, int), int, int>);
```

`is_sparrow<Fn, A, B>` and `IsSparrow` check a curried function
`A -> B -> C` by checking two arrows in sequence. [`map2`](../fp/kernel/ops/map2.h)
gets the two checks through `fmap` and `ap` as each argument arrives.
It does not directly require `IsSparrow`.

[`Either::fold`](../fp/data/either.h) compares both exact results.
The [default functor](../fp/core/functor.h) normalises the result for
storage. [`dollar`](../fp/kernel/ops/dollar.h) instead checks direct
invocation with the actual argument and function categories.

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
static_assert(meta::kleisli::is_kleisli_arrow<F, Next, int>);
static_assert(!meta::kleisli::is_kleisli_arrow<F, Other, int>);
```

For example, a function can take a `double` and return an integer
context even though that context cannot hold a `double`.

```cpp
template <std::integral T>
struct Integer {};

using Round = Integer<int> (*)(double);
static_assert(meta::kleisli::is_kleisli_arrow<Integer, Round, double>);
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
static_assert(meta::kleisli::is_kleisli_arrow<Result, KeepsError, int>);
static_assert(!meta::kleisli::is_kleisli_arrow<Result, ChangesError, int>);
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
| `is_vector`, `IsVector`           | A `std::vector`, including the `Vector` alias.                         |

```cpp
static_assert(meta::array::is_fixed_array<const int (&)[3]>);
static_assert(meta::array::is_init_list<std::initializer_list<int>>);
static_assert(meta::array::is_array_like<fp::Array<int, 3>>);
static_assert(!meta::array::is_array_like<fp::Vector<int>>);
static_assert(meta::array::is_vector<const fp::Vector<int>&>);
static_assert(!meta::array::is_fixed_array<int[]>);
```

[`pack`](../fp/internal/pack.h) and
[the free conversions](../fp/kernel/ops/arrays.h) use the individual
predicates to distinguish fixed and dynamic inputs. The combined concept
preserves the structure of its alternatives for overload resolution.
See the [styleguide](dev/styleguide.md) for the composition rule.

## String

[string.h](../fp/internal/meta/string.h) ·
[Examples](../test/src/internal/meta/string.cpp)

`meta::string::is_c_str` and `IsCStr` check whether decay gives
`char*` or `const char*`. Character buffers can therefore satisfy both the
fixed-array and C-string predicates. `pack` gives text precedence.
Use `toArray` to retain every character, including the terminator.

`is_str_view` and `IsStrView` recognise `std::string_view` through cv/ref
qualifiers. The [view length](value-system.md#character-pointers-and-buffers)
determines how many characters to copy.

```cpp
static_assert(meta::string::is_c_str<const char (&)[6]>);
static_assert(meta::array::is_fixed_array<const char (&)[6]>);
static_assert(!meta::string::is_c_str<fp::Array<char, 6>>);
static_assert(!meta::string::is_c_str<char**>);
static_assert(meta::string::is_str_view<const std::string_view&>);
```

## Pointers and products

[Pointer predicates](../fp/internal/meta/pointer.h) distinguish raw
data pointers from smart pointers. A character pointer also qualifies
as a C string. A function pointer remains a callable.
[Product predicates](../fp/internal/meta/product.h) identify the types
whose fields FP++ checks individually.

```cpp
static_assert(meta::pointer::is_data_ptr<const char*>);
static_assert(!meta::pointer::is_data_ptr<fp::Unit (*)(fp::Unit)>);
static_assert(meta::pointer::is_smart_ptr<const std::shared_ptr<int>&>);
static_assert(meta::product::is_tuple<fp::Tuple<>>);
static_assert(meta::product::is_pair<fp::Pair<int, fp::String>>);
static_assert(!meta::product::is_product<fp::Array<int, 2>>);
```

See the [pointer tests](../test/src/internal/meta/pointer.cpp) and
[product tests](../test/src/internal/meta/product.cpp).

## NonVolatile

[volatile.h](../fp/internal/meta/volatile.h) ·
[Examples](../test/src/internal/meta/volatile.cpp) ·
[Rejected inputs](../test/failure/internal/pack)

`is_non_volatile<A>` and `NonVolatile<A>` check the referred type before
deduction can discard qualifiers. [`pack`](../fp/internal/pack.h) uses
this check to reject [volatile inputs](value-system.md#volatile-inputs).
The array and string predicates still classify the input independently.

```cpp
static_assert(meta::is_non_volatile<const int&>);
static_assert(!meta::is_non_volatile<int* volatile&>);
static_assert(!meta::is_non_volatile<fp::Array<volatile int*, 2>>);
static_assert(!meta::is_non_volatile<fp::Tuple<int, volatile int&>>);
```

## Accepting an input

A station sends a move-only reading paired with its name as a C string.
We want to keep the reading and own a copy of the name.

```cpp
struct Reading {
    int value;
    explicit Reading(int n) : value(n) {}
    Reading(const Reading&) = delete;
    Reading(Reading&&) = default;
};

using Input = fp::Pair<Reading, const char*>;
using Row = fp::Pair<Reading, fp::String>;
```

[`CanAccept<T>`](../fp/internal/meta/accept.h) checks both fields
of the pair. FP++ accepts `Reading` as an ordinary class and recognises
the C string as text. The deleted copy constructor matters later.

```cpp
static_assert(meta::can_accept<Input&>);
static_assert(meta::can_accept<Input&&>);
static_assert(!meta::can_accept<fp::Array<int*, 0>>);
```

The last check rejects a forbidden element type even in an empty array.
See the [input tests](../test/src/internal/meta/accept.cpp) for the
rules on qualifiers, pointers and incomplete types.

## Cast

[cast.h](../fp/internal/meta/cast.h) ·
[Examples](../test/src/internal/meta/cast.cpp) ·
[Mapping reference](value-system.md#cast-reference)

`cast<T>` determines the result type. The reading keeps its type and the
station name becomes a `String`. Both ways of passing the pair give the
same result type.

```cpp
static_assert(std::is_same_v<fp::cast<Input&>, Row>);
static_assert(std::is_same_v<fp::cast<Input&&>, Row>);
static_assert(std::is_same_v<fp::cast<Reading&>, Reading>);
```

`IsFPValue<A>` requires an accepted type that is a **fixed point of
`cast`**. The declared type `A` must match `cast<A>` exactly.

```cpp
static_assert(meta::can_accept<const int>);
static_assert(!meta::is_fp_value<const int>);
static_assert(meta::is_fp_value<int>);
static_assert(!meta::is_fp_value<Input>);
static_assert(meta::is_fp_value<Row>);
```

The type-only cases `cast<>`, `cast<void>` and cv-qualified forms of
`void` yield `Nothing`. There is no `void` value to pass to `pack`.

```cpp
static_assert(std::is_same_v<fp::cast<>, fp::Nothing>);
static_assert(std::is_same_v<fp::cast<void>, fp::Nothing>);
static_assert(!meta::can_accept<void>);
```

## Packing

[packing.h](../fp/internal/meta/packing.h) ·
[Examples](../test/src/internal/meta/packing.cpp) ·
[Rejected calls](../test/failure/internal/pack)

`NeedsPacking<T>` compares the decayed input type with `cast<T>`. The
station name in `Input` has to become a `String`. In `Row` it already is one.

```cpp
static_assert(meta::needs_packing<Input&>);
static_assert(!meta::needs_packing<Row&>);
```

`CanPack<T>` asks whether this argument can supply the result. Packing
an lvalue would require the deleted copy constructor. Passing an rvalue
lets `pack` move the reading and copy the name into a `String`.

```cpp
static_assert(!meta::can_pack<Input&>);
static_assert(meta::can_pack<Input&&>);

int main() {
    Input input{Reading{42}, "north"};
    auto row = fp::pack(std::move(input));
    static_assert(std::is_same_v<decltype(row), Row>);
    assert(row.first.value == 42);
    assert(row.second == "north");
}
```

For collections, the check follows the elements that construction reads.
An initializer list supplies const elements. Moving an unchanged vector
can transfer its buffer without moving individual elements.

## Forwarding

[packing.h](../fp/internal/meta/packing.h) ·
[pack.h](../fp/internal/pack.h) ·
[Examples](../test/src/kernel/ops/pure.cpp) ·
[Rejected inputs](../test/failure/kernel/mixins/with_pure)

`fp::internal::pack::forward` calls `pack` when `NeedsPacking<T>` holds.
Otherwise it forwards the argument by reference, preserving its value
category. Both recursive packing and [`WithPure`](../fp/kernel/mixins/with_pure.h)
use this operation. Only `pack` is exposed in `fp` and it always returns a value.

`WithPure` checks that the result converts implicitly to the requested
value type. This lets [storage](dev/storage.md#constructing-a-value-in-place)
construct even an immovable value in place.

## Where the tools meet

For `fmap(classify)(reading)` in the [README](../README.md), the compiler
finds the value type `int` with `type_arg`, obtains `const char*` from
`arrow_result` and checks `CanPack`. The instance asks `cast` for
the stored result type. The C string packs into a `String` and
`Backend<String>` selects shared storage. The method probe
`HasMap` independently checks that the result agrees with
`rebind<Reading<int>, String>`.
