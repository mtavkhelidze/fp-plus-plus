<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Operations

**Everything is curried. The rest is commentary.**

> **Draft**

[Value system](value-system.md) · [Type system](type-system.md) ·
[Meta tools](meta-tools.md)

[Functions](#functions) · [Operators](#operators) ·
[Construction](#construction-and-access) · [Mapping](#mapping) ·
[Applying and combining](#applying-and-combining) · [Sequencing](#sequencing) ·
[`Either`](#either) · [Arrays and lists](#arrays-and-lists)

## Reading the signatures

Most operations take one argument at a time, as in `map2(f)(fa)(fb)`.
Three functions take their arguments together in C++ — `pipe(f, g)`,
`compose(g, f)` and `dollar(f, x)`.

The signatures follow the `@sig` annotations in
[ops](../fp/kernel/ops/ops.h), [types.h](../fp/data/types.h) and
[either.h](../fp/data/either.h). Use `fp` for free functions and
[`fp::syntax`](#operators) for operators.

- `name ::` introduces the signature. `A`, `B` and `C` stand for types.
  `F` is a type constructor and `F<A>` is a type such as `Sample<int>`.
- `Functor F =>` requires a [Functor instance](type-system.md#hierarchy) for `F`.
- `A -> B -> C` reads as `A -> (B -> C)`. A curried function takes one
  argument and returns a function waiting for the next. Parentheses in
  `(A -> B) -> C` mean the first argument is itself a function.
- Where an operation stores a result of type `B`, the stored type may be
  `cast<B>`. For example, mapping a function returning `const char*` can
  produce `Sample<String>`.

The public header exposes no `curry`, `flatten`, `fish` or `>>=`.
Use nested lambdas for curried functions and `flatMap` for sequencing.

## Example setup

Insert the remaining C++ examples in order inside `main`.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <initializer_list>
#include <string>
#include <tuple>
#include <type_traits>

template <typename A>
struct Sample
    : fp::internal::storage::EnableStorage<Sample<A>>
    , fp::kernel::mixins::WithMonad<Sample<A>> {
    static auto extract(const Sample& fa) -> const A& { return fa.get(); }
};

int main() {
    using namespace fp;
    using namespace fp::syntax;

    const auto twice = [](int a) { return 2 * a; };
    const auto inc = [](int a) { return a + 1; };
    const auto sub = [](int a) {
        return [a](int b) { return a - b; };
    };
    const auto x = pure<Sample>(10);
    const auto y = pure<Sample>(3);

    // Insert examples here.
}
```

## Functions

```text
identity :: A -> A
always   :: A -> B -> A
flip     :: (A -> B -> C) -> B -> A -> C
dollar   :: (A -> B) -> A -> B
pipe     :: (A -> B) -> (B -> C) -> A -> C
compose  :: (B -> C) -> (A -> B) -> A -> C
```

[`identity`](../fp/kernel/ops/identity.h) preserves lvalue references and
returns rvalues by value. [`always`](../fp/kernel/ops/always.h) captures
its first argument by value, ignores the second and returns a copy.
[`flip`](../fp/kernel/ops/flip.h) exchanges the two arguments of a curried
function. It captures the second argument while waiting for the first.

```cpp
assert(identity(10) == 10);
assert(always(10)("unused") == 10);
assert(sub(10)(3) == 7);
assert(flip(sub)(3)(10) == 7);
```

[`dollar`](../fp/kernel/ops/dollar.h) uses `std::invoke`. It forwards the
callable and argument, rejects a `void` result and preserves result references.
[`pipe`](../fp/kernel/ops/pipe.h) runs functions from left to right.
[`compose`](../fp/kernel/ops/compose.h) runs them from right to left. Both
accept one or more functions. A single function comes back by value. For
multiple stages the captured functions must work as const lvalues and each
result must be a valid non-void input to the next stage.

```cpp
assert(dollar(inc, 10) == 11);
assert(pipe(twice, inc)(10) == 21);
assert(compose(inc, twice)(10) == 21);
assert(pipe(inc)(10) == 11);
assert(compose(inc, twice, inc)(10) == 23);
```

## Operators

Import [`fp::syntax`](../fp/syntax/syntax.h) to opt in.

| Operator | Free call | Meaning |
| --- | --- | --- |
| `f \| g` | `pipe(f, g)` | Apply `f`, then `g`. |
| `g * f` | `compose(g, f)` | Compose right to left. |
| `f &= x` | `dollar(f, x)` | Apply `f` to `x` and return by value. |

```cpp
assert(((twice | inc) &= 10) == 21);
assert(((inc * twice) &= 10) == 21);
```

Use `dollar(f, x)` directly to preserve a reference result.
C++ requires at least one operand of an overloaded operator to have
class or enumeration type. Lambdas qualify.

See the tests for [always](../test/src/kernel/ops/always.cpp),
[flip](../test/src/kernel/ops/flip.cpp), [pipe](../test/src/kernel/ops/pipe.cpp),
[compose](../test/src/kernel/ops/compose.cpp) and
[operators](../test/src/syntax/operators.cpp).

## Construction and access

```text
unit    :: () -> Unit
pure    :: (Pointed F, CanPack T) => T -> F<cast<T>>
extract :: HasExtract F<A> => F<A> -> A
lift    :: Pointed F => (A -> B) -> A -> F<cast<B>>
```

[`unit()`](../fp/data/types.h) returns a value of type `Unit`.

For plain values, see [`pack`](value-system.md#packing-a-value)
and [`fp::string`](value-system.md#constructors).

[`pure<F>(x)`](../fp/kernel/ops/pure.h) takes a unary type constructor
and infers the [value type](value-system.md#choosing-a-value-type) from `x`.
It checks that `Pointed<F>::pure(x)` returns exactly `F<cast<T>>`.
[`lift<F>(f)`](../fp/kernel/ops/lift.h) returns a reusable function
that passes the result of `f` to `pure<F>`.

```cpp
auto text = pure<Sample>("ready");
static_assert(std::is_same_v<decltype(text), Sample<String>>);
assert(extract(text) == "ready");
assert(extract(pure<Sample>(unit())) == unit());

const auto measure = lift<Sample>(twice);
assert(extract(measure(10)) == 20);
```

[`extract`](../fp/kernel/ops/extract.h) requires `HasExtract` and returns
`const A&` for `Sample<A>`. See [ownership and extract](value-system.md#ownership-and-extract)
for the lifetime of that reference.

See the [construction tests](../test/src/kernel/ops/pure.cpp) and
[lifting tests](../test/src/kernel/ops/lift.cpp).

## Mapping

```text
fmap     :: Functor F => (A -> B) -> F<A> -> F<cast<B>>
as       :: Functor F => A -> F<B> -> F<A>
discard  :: Functor F => F<A> -> F<Unit>
fproduct :: Functor F => (A -> B) -> F<A> -> F<Tuple<A, B>>
```

[`fmap(f)`](../fp/kernel/ops/fmap.h) returns a reusable function.
It captures `f` by value and invokes it as a const lvalue. Pass a move-only
function as an rvalue. Its result must be [packable](meta-tools.md#packing).
`fmap(f)(fa)` and `fa.map(f)` use the same [instance](type-system.md#instances-and-storage).

```cpp
const auto doubleSample = fmap(twice);
assert(extract(doubleSample(x)) == 20);
assert(extract(doubleSample(y)) == 6);
assert(extract(x.map(twice)) == 20);
assert(extract((fmap(twice) | fmap(inc)) &= x) == 21);
```

[`as`](../fp/kernel/ops/as.h) maps `always(value)` over the context.
[`discard`](../fp/kernel/ops/discard.h) uses `as(unit())`.
[`fproduct`](../fp/kernel/ops/fproduct.h) uses `fmap` to pair each value
`a` with `f(a)`. Both expressions below produce the same tuple.

```cpp
assert(extract(as("done")(x)) == "done");        // x.as("done")
assert(extract(discard(x)) == unit());           // x.discard()
const auto pair = fproduct(twice)(x);            // x.fproduct(twice)
const auto mapped = fmap([twice](int a) { return Tuple{a, twice(a)}; })(x);
assert(extract(pair) == extract(mapped));
assert((extract(pair) == Tuple<int, int>{10, 20}));
```

The default functor packs both elements of the tuple. A function
returning a C string therefore contributes a `String`.

```cpp
auto tagged = fproduct([](int) { return "indoor"; })(x);
static_assert(std::is_same_v<decltype(tagged), Sample<Tuple<int, String>>>);
assert(std::get<1>(extract(tagged)) == "indoor");
```

See the tests for [fmap](../test/src/kernel/ops/fmap.cpp),
[as](../test/src/kernel/ops/as.cpp), [discard](../test/src/kernel/ops/discard.cpp)
and [fproduct](../test/src/kernel/ops/fproduct.cpp).

## Applying and combining

```text
ap      :: Apply F => F<A -> B> -> F<A> -> F<B>
map2    :: Apply F => (A -> B -> C) -> F<A> -> F<B> -> F<C>
zipWith :: Apply F => (A -> B -> C) -> F<A> -> F<B> -> F<C>
product :: Apply F => F<A> -> F<B> -> F<Tuple<A, B>>
zip     :: Apply F => F<A> -> F<B> -> F<Tuple<A, B>>
andThen :: Apply F => F<A> -> F<B> -> F<B>
before  :: Apply F => F<A> -> F<B> -> F<A>
```

[`ap(ff)(fa)`](../fp/kernel/ops/ap.h) takes the wrapped function first.
In `fa.ap(ff)`, the value is the receiver.

```cpp
const auto wrapped = pure<Sample>(twice);
assert(extract(ap(wrapped)(x)) == 20);
assert(extract(x.ap(wrapped)) == 20);
```

[`map2`](../fp/kernel/ops/map2.h) applies a curried function to two inputs.
The first step, `fmap(sub)(x)`, produces a wrapped function waiting for the
second input. `ap` applies it to `y`. This also explains why `map2(sub)(x)`
can be reused. [`zipWith`](../fp/kernel/ops/zip.h) delegates to `map2`.

```cpp
const auto fromTen = map2(sub)(x);
assert(extract(fromTen(y)) == 7);
assert(extract(fromTen(x)) == 0);
assert(extract(ap(fmap(sub)(x))(y)) == 7);
assert(extract(zipWith(sub)(x)(y)) == 7);
assert(extract(x.map2(sub)(y)) == 7);
assert(extract(x.zipWith(sub)(y)) == 7);
```

[`product`](../fp/kernel/ops/product.h) combines two values into a tuple
using `map2`. [`zip`](../fp/kernel/ops/zip.h) names the same operation.
[`andThen` and `before`](../fp/kernel/ops/andThen.h) keep the second and
first values respectively. The library defines `andThen` as
`map2(always(identity))` and `before` as `flip(andThen)`. Both inputs are
already constructed when supplied. These operations do not defer construction
of the second argument.

```cpp
const Tuple<int, int> expected{10, 3};
assert(extract(product(x)(y)) == expected);  // x.product(y)
assert(extract(zip(x)(y)) == expected);      // x.zip(y)
assert(extract(andThen(x)(y)) == 3);         // x.andThen(y)
assert(extract(before(x)(y)) == 10);         // x.before(y)
```

Only `ap` in this group accepts `Either` directly. `map2` currently matches
a unary `F<A>` for its first context, and all the other operations in this
group build on `map2`.

See [ap](../test/src/kernel/ops/ap.cpp), [map2](../test/src/kernel/ops/map2.cpp),
[product](../test/src/kernel/ops/product.cpp),
[andThen and before](../test/src/kernel/ops/andThen.cpp) and
[instance methods](../test/src/kernel/mixins/with_apply.cpp).

## Sequencing

```text
flatMap :: Monad F => (A -> F<B>) -> F<A> -> F<B>
```

When `f` returns `F<B>`, [`flatMap(f)(fa)`](../fp/kernel/ops/flatMap.h)
returns `F<B>`. Mapping the same function yields `F<F<B>>`.

```cpp
const auto label = [](int n) { return pure<Sample>(std::to_string(n)); };
auto nested = fmap(label)(x);
auto single = flatMap(label)(x);
static_assert(std::is_same_v<decltype(nested), Sample<Sample<String>>>);
static_assert(std::is_same_v<decltype(single), Sample<String>>);
assert(extract(single) == "10");
assert(extract(y.flatMap(label)) == "3");
```

The free call checks `IsApplicative<F>` and
[`IsKleisliArrow<F, Fn, A>`](meta-tools.md#kleisli) for unary `F`.

[Monad laws](type-system.md#laws) · [Free calls](../test/src/kernel/ops/flatMap.cpp) ·
[Methods](../test/src/kernel/mixins/with_monad.cpp)

## Either

```text
left     :: CanPack L => L -> Left<cast<L>, R>
right    :: CanPack R => R -> Right<L, cast<R>>
is_left  :: Either<L, R> -> Bool
is_right :: Either<L, R> -> Bool
```

[`left<R>(x)` and `right<L>(y)`](../fp/data/either.h) infer and normalise
the supplied branch. The template argument specifies the **opposite**
branch. It defaults to `Nothing`. `Left<L, R>` and `Right<L, R>` are both
aliases for `Either<L, R>`. The predicates return C++ `bool`.

```cpp
auto ok = right<String>(10);
auto bad = left<int>("missing");
static_assert(std::is_same_v<decltype(ok), Either<String, int>>);
static_assert(std::is_same_v<decltype(bad), decltype(ok)>);
assert(is_right(ok) && ok.is_right());
assert(is_left(bad) && bad.is_left());
```

Both branches need valid FP++ value types, including the inactive branch.
For example, `right<int*>(42)` fails because the error type is a
[data pointer](value-system.md#data-pointers).
The factories forward the original argument to the explicitly typed
`Either<L, R>::left` or `Either<L, R>::right`. Native arrays retain their
bounds. See [arrays and matrices](value-system.md#arrays-and-matrices).

### Which branch can change type?

An operation on one branch of `Either<L, R>` may change only that
branch's type. The opposite type stays **exactly** the same, even when
the operation skips its function.

| Operation | Input | Result |
| --- | --- | --- |
| Right only | `Either<L, A>` | `Either<L, B>` |
| Left only | `Either<A, R>` | `Either<B, R>` |

Changing both types requires an explicit transformation of both branches.
FP++ never implicitly widens the opposite type.

`fmap` maps a Right and preserves a Left. Both calls below produce
`Either<String, double>`, although only the first invokes `halve`.

```cpp
auto halve = [](int n) { return n / 2.0; };
auto half = fmap(halve)(ok);
auto error = fmap(halve)(bad);
static_assert(std::is_same_v<decltype(half), Either<String, double>>);
static_assert(std::is_same_v<decltype(error), Either<String, double>>);
assert(is_right(half));
assert(is_left(error));
```

The same right-biased behaviour applies to `as`, `discard` and `fproduct`.
`ap` requires matching left types. When both arguments are Left, the
function-side Left wins. To consume the result, use the member
`fold(onLeft, onRight)`. Both [arrows](meta-tools.md#arrow) must return
the same non-void type.

```cpp
const auto show = [](const Either<String, int>& value) {
    return value.fold(
      [](const String& error) { return error; },
      [](int n) { return std::to_string(n); }
    );
};
assert(show(fmap(twice)(ok)) == "20");
assert(show(fmap(twice)(bad)) == "missing");
assert(show(ap(right<String>(inc))(ok)) == "11");
using Transform = int (*)(int);
const auto missingFunction = left<Transform>("no function");
assert(show(ap(missingFunction)(bad)) == "no function");
```

For right-biased `flatMap`, the rule requires a function
`A -> Either<L, B>` for an input `Either<L, A>`. For example, a function
returning `Either<bool, double>` cannot propagate a `String` error from
`Either<String, int>`.

FP++ supplies free `fmap` and `ap` for `Either`. The branch rule describes
the contract. The current API has no `Either` support for `flatMap`,
`leftMap`, `bimap`, `.map()` or `.ap()`. See the
[Either tests](../test/src/data/either.cpp).

## Arrays and lists

```text
toArray  :: IsFixedArray A => A -> Array<E, N>
toVector :: initializer_list<A> -> Vector<E>
```

[`toArray` and `toVector`](../fp/kernel/ops/arrays.h) produce owned
containers. `E` is the converted element type. `toArray` accepts a bounded
native array or `std::array` and keeps the extent `N`. `toVector` copies
from a `std::initializer_list`. Nested conversions preserve fixed dimensions
and let dynamic rows keep their own sizes.

```cpp
int raw[]{10, 3};
auto fixed = toArray(raw);
auto names = toVector({"indoor", "outdoor"});
static_assert(std::is_same_v<decltype(fixed), Array<int, 2>>);
static_assert(std::is_same_v<decltype(names), Vector<String>>);
raw[0] = 0;
assert(fixed[0] == 10);
assert(names[1] == "outdoor");
auto row = right<String>(raw);
static_assert(std::is_same_v<decltype(row), Either<String, Array<int, 2>>>);
assert(is_right(row));
```

For character buffers, see [text vs. arrays](value-system.md#constructors).
See the [conversion tests](../test/src/kernel/ops/arrays.cpp) and
[cast reference](value-system.md#cast-reference).

[User manual](user-manual.md) · [Typeclass HOWTO](dev/typeclass-howto.md) ·
[Documentation index](../README.md)
