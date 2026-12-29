<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Free functions

> **Draft**

Start here when you know what you want to compute. To apply `f` to an ordinary
value, write `f(x)`. To apply it inside a context, write `fmap(f)(fx)`. If the
function itself lives in a context, write `ap(ff)(fx)`. If the function already
returns a value in that context, write `flatMap(f)(fx)`.

Free functions are the common interface. They connect a call written in C++ to
the [meta tools](meta-tools.md), [type system](type-system.md) and
[storage](storage.md). For example, `pure<F>(x)` uses `cast` to select the
stored type, then asks the resulting type to construct the value. `fmap`
checks the callable against the stored argument and dispatches to the
appropriate `Functor`. The default implementation normalises the result and
constructs the next value. The [architecture guide](architecture.md) traces
the complete call.

The instance method `fx.map(f)` delegates to `fmap(f)(fx)`. The mixin uses
compile-time inheritance and a static cast to the concrete type. It adds no
virtual dispatch or per-instance state for `map`. A type can also support
`fmap` without offering a method, as [Either](#either) does.

## Reading the signatures

This reference follows the `@sig` annotations in
[pack.h](../fp/internal/pack.h),
[value constructors](../fp/kernel/ctor/ctor.h),
[operations](../fp/kernel/ops/ops.h), [types.h](../fp/data/types.h) and
[either.h](../fp/data/either.h). The public header exposes these functions
and callable objects in `fp`.

- `name ::` introduces the signature. `A`, `B` and `C` stand for types.
  `F` is a type constructor and `F<A>` is a type such as `Sample<int>`.
- `Functor F =>` states a capability. The text beside the operation explains
  how the C++ implementation checks it.
- `A -> B -> C` reads as `A -> (B -> C)`. A curried function takes one
  argument and returns a function waiting for the next. Parentheses in
  `(A -> B) -> C` mean the first argument is itself a function.
- The signatures describe value flow. Use the examples for C++ argument
  grouping, template arguments, ownership and references. `pipe(f, g)`
  and `dollar(f, x)`, for instance, each take two arguments in one call.
- Where an operation stores a result of type `B`, the stored type may be
  `cast<B>`. For example, mapping a function returning `const char*` can
  produce `Sample<String>`.

The public header exposes no `curry`, `flatten`, `fish` or `>>=`.
Use nested lambdas for curried functions and `flatMap` for sequencing.

## Example setup

The examples below use a small user-defined type with the default instances.
`WithPure` supplies `pure` and `extract`. `WithMonad` includes the functor
and applicative mixins. You can paste the remaining C++ blocks in order inside
`main`.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <initializer_list>
#include <string>
#include <tuple>
#include <type_traits>

template <typename A>
struct Sample
    : fp::kernel::mixins::WithPure<Sample<A>>
    , fp::kernel::mixins::WithMonad<Sample<A>> {};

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

assert(((twice | inc) &= 10) == 21);
assert(((inc * twice) &= 10) == 21);
```

Import `fp::syntax` to use the operators. `f | g` builds `pipe(f, g)`,
`g * f` builds `compose(g, f)`, and `f &= x` applies `f` to `x`. The last
operator returns by value, so use `dollar(f, x)` if a reference result matters.
Ordinary C++ operator overload rules apply. At least one operand must have
class or enumeration type. Lambdas work well here.

See the tests for [always](../test/src/kernel/ops/always.cpp),
[flip](../test/src/kernel/ops/flip.cpp), [pipe](../test/src/kernel/ops/pipe.cpp),
[compose](../test/src/kernel/ops/compose.cpp) and
[operators](../test/src/syntax/operators.cpp).

## Construction and access

```text
unit    :: () -> Unit
pack    :: CanPack T => T -> cast<T>
string  :: IsCStr T => T -> String
pure    :: WithPure F, A = fp::cast<T> => T -> F<A>
extract :: WithPure F => F<A> -> A
lift    :: WithPure F => (A -> B) -> A -> F<B>
```

[`unit()`](../fp/data/types.h) returns a value of type `Unit`.

[`pack(x)`](../fp/internal/pack.h) returns the ordinary value described
by [`cast<T>`](type-system.md#cast-reference). It packs fields and
elements recursively. Here a pair keeps its integer and gains an owned
string.

```cpp
char name[] = "north";
auto station = pack(Pair<int, const char*>{7, name});
static_assert(std::is_same_v<decltype(station), Pair<int, String>>);
name[0] = 'N';
assert(station.first == 7);
assert(station.second == "north");
```

Use `pack(x)` when you need the value itself. Use `pure<F>(x)` directly
when you need a value in a context. See the
[packing tests](../test/src/internal/pack.cpp) and
[copying and moving](type-system.md#copying-and-moving).

[`fp::string`](../fp/kernel/ctor/string.h) copies a C string into an owned
`String`. It respects the bound of a character array even when the buffer
has no terminator. See
[character pointers and buffers](type-system.md#character-pointers-and-buffers)
and the [constructor tests](../test/src/kernel/ctor/string.cpp).

```cpp
char buffer[2] = {'h', 'i'};
auto greeting = fp::string(buffer);
static_assert(std::is_same_v<decltype(greeting), String>);
buffer[0] = 'H';
assert(greeting == "hi");
```

[`pure<F>(x)`](../fp/kernel/ops/pure.h) selects `F<cast<T>>` and forwards
the argument to its `pure`. [`lift<F>(f)`](../fp/kernel/ops/lift.h) builds a
function that calls `f` on an ordinary input, then passes the result to
`pure<F>`. These factories take a unary type constructor.

```cpp
auto text = pure<Sample>("ready");
static_assert(std::is_same_v<decltype(text), Sample<String>>);
assert(extract(text) == "ready");
assert(extract(pure<Sample>(unit())) == unit());

const auto measure = lift<Sample>(twice);
assert(extract(measure(10)) == 20);
```

[`extract`](../fp/kernel/ops/extract.h) requires `HasExtract` and returns
`const A&` for `Sample<A>`. Use a named owner when you keep that reference.
Copy the result if it must outlive the owner. In the assertions above, the
temporary remains alive until the end of the full expression.

```cpp
const auto& ref = extract(text);
const auto copy = extract(pure<Sample>("ready"));
assert(ref == copy);
```

See [ownership and extract](storage.md#ownership-and-extract),
[construction tests](../test/src/kernel/ops/pure.cpp),
[lifting tests](../test/src/kernel/ops/lift.cpp) and
[storage selection tests](../test/src/internal/storage/backend.cpp).

## Mapping

```text
fmap     :: Functor F => (A -> B) -> F<A> -> F<B>
as       :: Functor F => A -> F<B> -> F<A>
discard  :: Functor F => F<A> -> F<Unit>
fproduct :: Functor F => (A -> B) -> F<A> -> F<Tuple<A, B>>
```

[`fmap`](../fp/kernel/ops/fmap.h) checks `IsFunctor<F>` and `IsArrow` for
the last FP++ type argument, then calls `Functor<F>::map`. The generic
implementation uses `pure` and `extract`. A specialised instance can implement
mapping itself, as [OpaqueFunctor](../test/src/kernel/mixins/with_functor.cpp)
does. The returned function `fmap(f)` is reusable.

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
ap      :: Applicative F => F<A -> B> -> F<A> -> F<B>
map2    :: Applicative F => (A -> B -> C) -> F<A> -> F<B> -> F<C>
zipWith :: Applicative F => (A -> B -> C) -> F<A> -> F<B> -> F<C>
product :: Applicative F => F<A> -> F<B> -> F<Tuple<A, B>>
zip     :: Applicative F => F<A> -> F<B> -> F<Tuple<A, B>>
andThen :: Applicative F => F<A> -> F<B> -> F<B>
before  :: Applicative F => F<A> -> F<B> -> F<A>
```

[`ap`](../fp/kernel/ops/ap.h) takes a function in a context first, then
a value in a compatible context. It checks the stored function against the
stored value with `IsArrow` and requires a valid `Applicative<F>::ap` call.
For instance methods, the value is the receiver.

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
[instance methods](../test/src/kernel/mixins/with_applicative.cpp).

## Sequencing

```text
flatMap :: Monad F => (A -> F<B>) -> F<A> -> F<B>
```

[`flatMap`](../fp/kernel/ops/flatMap.h) takes a function that already
returns a value in the same context. The default `Monad<F>` instance
extracts the input and returns the function's result directly. Mapping the
same function with `fmap` would wrap its result again.

```cpp
const auto label = [](int n) { return pure<Sample>(std::to_string(n)); };
auto nested = fmap(label)(x);
auto single = flatMap(label)(x);
static_assert(std::is_same_v<decltype(nested), Sample<Sample<String>>>);
static_assert(std::is_same_v<decltype(single), Sample<String>>);
assert(extract(single) == "10");
assert(extract(y.flatMap(label)) == "3");
```

The free operation requires a unary `F`, `IsApplicative<F>` and
[`IsKleisliArrow<F, Fn, A>`](meta-tools.md#kleisli). It dispatches to
`Monad<F>::flatMap`. See [sequencing tests](../test/src/kernel/ops/flatMap.cpp)
and [method tests](../test/src/kernel/mixins/with_monad.cpp).

### Monad laws

The [law definitions](../fp/laws/monad_laws.h) compare the values
obtained through `extract`. The [property tests](../test/src/core/monad.cpp)
exercise three laws through the free operations.

- **Left identity.** `flatMap(f)(pure<F>(a))` gives the same result as
  `f(a)`.
- **Right identity.** Binding `fa` to a function that returns
  `pure<F>(a)` for each input `a` preserves `fa`.
- **Associativity.** Applying `flatMap(f)` and then `flatMap(g)` to `fa`
  gives the same result as binding `fa` once to a function that returns
  `flatMap(g)(f(a))`.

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

Both branch types must be valid payloads, including the inactive one.
For example, `right<int*>(42)` fails because the error type is a
[data pointer](type-system.md#data-pointers).
The factories forward the original argument to the explicitly typed
`Either<L, R>::left` or `Either<L, R>::right`. Native arrays retain their
bounds. See [arrays and matrices](type-system.md#arrays-and-matrices).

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
`fold(onLeft, onRight)`. Both callables must return the same non-void type.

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

Calling `toArray("hi")` keeps all three characters, including the terminator.
`pack("hi")`, `fp::string("hi")` and `pure<Sample>("hi")` use the two
characters before it.
For a list passed to `pure`, give it a type, for example
`pure<Sample>(std::initializer_list<int>{10, 3})`. See the
[conversion tests](../test/src/kernel/ops/arrays.cpp) and
[cast reference](type-system.md#cast-reference).

[User manual](user-manual.md) · [Typeclass HOWTO](typeclass-howto.md) ·
[Documentation index](../README.md)
