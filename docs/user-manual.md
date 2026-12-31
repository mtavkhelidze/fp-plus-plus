<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# FP++ user manual

> **Draft**

[FP++](../README.md) · [Operations](operations.md) ·
[Value system](value-system.md) · [Type system](type-system.md)

Suppose a weather station reports a temperature in degrees Celsius. A
local sensor always has a reading. A remote sensor can be offline. We want
one function that turns a temperature into a message and works with both.

## Start with a value

Include `<fp/fp.h>`. This is a complete program. For the rest of the
chapter, insert each example in order at the end of `main`.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <tuple>
#include <type_traits>

namespace mixins = fp::kernel::mixins;

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>>,
                 mixins::WithMonad<Reading<A>> {
    static auto extract(const Reading& fa) -> const A& { return fa.get(); }
};

int main() {
    using namespace fp;
    using namespace fp::syntax;

    auto outdoor = pure<Reading>(-3);
    static_assert(std::is_same_v<decltype(outdoor), Reading<int>>);
    assert(extract(outdoor) == -3);

    // Add the following examples here.
}
```

`Reading` uses [default storage](dev/storage.md) and defines `extract`.
The [`WithMonad` mixin](type-system.md#concepts-and-mixins) supplies the
methods used below.

`pure<Reading>(x)` creates a reading that owns its value. `extract`
returns a const reference to that value. If the result has to survive
the reading, take a copy with `auto value = extract(outdoor)`. See
[ownership and extract](value-system.md#ownership-and-extract).

To work with a plain value, use `pack`. It converts the fields of a
tuple, including any nested arrays, vectors or pairs.

```cpp
char name[] = "north";
auto entry = pack(Tuple{7, name});
static_assert(std::is_same_v<decltype(entry), Tuple<int, String>>);
name[0] = 'N';
assert(std::get<1>(entry) == "north");
```

Pass the same tuple directly to `pure<Reading>` to get a
`Reading<Tuple<int, String>>`. FP++ copies the characters into a `String`.
For other [data pointers](value-system.md#data-pointers), including smart
pointers, check for absence at the C++ interface and pass the value itself.

## Turn a function into a reusable operation

Start with two functions that know nothing about readings.

```cpp
auto classify = [](int c) { return c <= 0 ? "freezing" : "above freezing"; };
auto report = [](const String& state) { return "Sensor: " + state; };

auto classifyReading = fmap(classify);
auto status = classifyReading(outdoor);
static_assert(std::is_same_v<decltype(status), Reading<String>>);
assert(extract(status) == "freezing");

auto indoor = pure<Reading>(19);
assert(extract(classifyReading(indoor)) == "above freezing");
```

`fmap(classify)` saves the function for later. Giving it a reading runs
the function on the value inside. The outer type stays `Reading`. The
value type changes from `int` to `String` because FP++ normalises the
returned C string when it constructs the result. The original reading
is still available.

The same idea gives three useful operations with different inputs.

| You have | Use | What you get here |
| --- | --- | --- |
| A value `-3` | `pure<Reading>(-3)` | `Reading<int>` |
| A plain function and a value | `lift<Reading>(classify)(-3)` | `Reading<String>` |
| A plain function and a reading | `fmap(classify)(outdoor)` | `Reading<String>` |

```cpp
auto classifyRaw = lift<Reading>(classify);
assert(extract(classifyRaw(-3)) == extract(status));
```

## Compose the steps

```cpp
auto describe = pipe(fmap(classify), fmap(report));
auto message = describe(outdoor);
assert(extract(message) == "Sensor: freezing");

auto backwards = compose(fmap(report), fmap(classify));
assert(extract(backwards(outdoor)) == extract(message));
```

`pipe(f, g)` reads in execution order. `compose(g, f)` reads like
`g(f(x))`. In each case the result is a function. Apply it to as many
readings as you like.

The operator forms are available through `fp::syntax`. Parentheses make
the boundary between composition and application explicit.

```cpp
auto forward = fmap(classify) | fmap(report);
auto reverse = fmap(report) * fmap(classify);

assert(extract(forward &= outdoor) == extract(message));
assert(extract(reverse(outdoor)) == extract(message));
assert(extract(outdoor.map(classify).map(report)) == extract(message));
```

Here `|` joins two functions and `&=` applies a function to a value.
FP++'s overload of `&=` leaves the pipeline reusable. The name of the
free operation for application is `dollar(f, x)`. See
[operators](operations.md#operators) for reference semantics.

## Combine two readings

How much warmer is it indoors? We have two readings. We want a single
reading containing their difference.

```cpp
auto difference = [](int inside) {
    return [inside](int outside) { return inside - outside; };
};

auto warmerBy = map2(difference)(indoor);
assert(extract(warmerBy(outdoor)) == 22);
assert(extract(warmerBy(pure<Reading>(5))) == 14);
```

`difference` is **curried**. Calling `difference(19)` gives a function
waiting for the outside temperature. Calling `difference(19)(-3)` gives
`22`. Write the two lambdas directly when adapting a two-argument C++
function.

We can also build `map2` ourselves in two steps.

```cpp
auto subtractFromIndoor = fmap(difference)(indoor);
auto delta = ap(subtractFromIndoor)(outdoor);

assert(extract(delta) == 22);
assert(extract(outdoor.ap(subtractFromIndoor)) == 22);
assert(extract(indoor.map2(difference)(outdoor)) == 22);
```

`fmap` puts the partially applied function inside a reading. `ap` applies
that function to the value in another reading. The method form puts the
value on the left of the dot.

Sometimes the useful result is the pair itself, or only one of the two
values.

```cpp
auto pair = zip(indoor)(outdoor);
const auto& [inside, outside] = extract(pair);
assert(inside == 19 && outside == -3);
assert(extract(before(indoor)(outdoor)) == 19);
assert(extract(andThen(indoor)(outdoor)) == -3);
```

Both arguments here are already computed values. `before` and `andThen`
select a result. They do not delay evaluation of their arguments.

## When the next step returns a reading

Suppose we know a station's name and have a lookup function that already
returns a reading. The next computation depends on the name.

```cpp
auto station = pure<Reading>("roof");
auto lookup = [](const String& name) {
    return pure<Reading>(name == "roof" ? -3 : 19);
};

auto nested = fmap(lookup)(station);
static_assert(std::is_same_v<decltype(nested), Reading<Reading<int>>>);
assert(extract(extract(nested)) == -3);

auto temperature = flatMap(lookup)(station);
static_assert(std::is_same_v<decltype(temperature), Reading<int>>);
assert(extract(temperature) == -3);
assert(extract(station.flatMap(lookup).map(classify)) == "freezing");
```

`fmap` keeps the context around whatever the function returns. Use
`flatMap` when the function already returns the desired context. The
current implementation handles unary constructors such as `Reading`.

## Either

A remote sensor can return a temperature or a diagnostic. Use
`Either<String, int>` for this decision. By convention Left carries the
error and Right carries the successful value.

```cpp
auto online = right<String>(-3);
auto offline = left<int>("offline");
static_assert(std::is_same_v<decltype(online), Either<String, int>>);
static_assert(std::is_same_v<decltype(offline), decltype(online)>);

auto success = describe(online);
auto failure = describe(offline);
static_assert(std::is_same_v<decltype(success), Either<String, String>>);
assert(is_right(success));
assert(is_left(failure));
```

This is **the same `describe`** we used for `Reading`. We can reuse it
because `fmap` chooses the implementation when the argument arrives.
On Right it runs the transformation. On Left it skips the function and
preserves the diagnostic. The result type still reflects the change to
the successful branch.

### Construction

- `left<int>("offline")` infers the left type and specifies the right.
- `right<String>(-3)` specifies the left type and infers the right.
- `left("offline")` and `right(-3)` leave the opposite branch as
  `Nothing`. Supply that type if both outcomes must have the same type.
- `Either<String, int>::right(-3)` fixes both types up front.
- `Left<L, R>` and `Right<L, R>` name the same `Either<L, R>` type.
  Check the active branch with `is_left` or `is_right`.

The free factories infer the active branch type with `cast`. For example,
given `int xs[3]`, `right<String>(xs)` produces an
`Either<String, Array<int, 3>>`. The static factories use the same
[packing rules](value-system.md#choosing-a-value-type) for the specified type.

### Consume both branches with `fold`

```cpp
auto render = [](const Either<String, String>& result) {
    return result.fold(
        [](const String& error) { return "Unavailable: " + error; },
        [](const String& text) { return text; }
    );
};

assert(render(success) == "Sensor: freezing");
assert(render(failure) == "Unavailable: offline");
```

Only one handler runs, even when both branches have the same type. The
Left handler comes first. Both handlers must return exactly the same
non-`void` type. `fold` is the public way to obtain a result from `Either`.

### A function that can also be unavailable

```cpp
auto adjust = [](int c) { return c + 1; };
auto calibration = right<String>(adjust);
auto adjusted = ap(calibration)(online);
auto value = adjusted.fold(
    [](const String&) { return 0; },
    [](int c) { return c; }
);
assert(value == -2);
```

The second handler deliberately returns an `int` by value. Replacing it
with `identity` here would return `const int&` for the stored argument.
That fails the exact result-type check against the first handler's `int`.

Both operands of `ap` must agree on the Left type. A Left on the function
side wins if both operands fail. Free `fmap` and `ap` support `Either`.
Use them directly. `Either` has no `.map` or `.ap` methods, and the
current `map2`, `product` and `flatMap` paths are unary.

## Where to go next

- [Operations](operations.md) lists the available functions and argument order.
- [Value system](value-system.md) explains which inputs become owned values.
- [Type system](type-system.md) explains the behaviour of each typeclass.
- [Architecture](architecture.md) follows the path from a call to storage.
- [Typeclass HOWTO](dev/typeclass-howto.md) shows how to give a type new behaviour.
- The tests for [operators](../test/src/syntax/operators.cpp),
  [map2](../test/src/kernel/ops/map2.cpp) and [Either](../test/src/data/either.cpp)
  give more examples with expected results.
