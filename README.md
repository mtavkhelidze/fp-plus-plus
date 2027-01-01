<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# FP++

**FP the hell out of C++**

> **Draft**

FP++ is a header-only C++20 library for functional programming, inspired
by Scala and [Cats](https://typelevel.org/cats/). Free functions such as
`fmap` and `ap` use typeclasses to select an implementation at compile time.

The same `fmap` pipeline works with a guaranteed value in `Id<int>`
and a result that may be an error in `Either<String, int>`.

```cpp
auto describe = fmap(classify) | fmap(report);

auto local  = describe(pure<Id>(-3));
auto remote = describe(right<String>(-3));
auto failed = describe(left<int>("offline"));
```

For `Id` and `Right`, the pipeline applies `classify` and then
`report` to the stored value. For `Left`, it preserves the error
`"offline"` without calling either function.

## One computation, five ways

[`Id<A>`](docs/type-system.md#instances-and-storage) holds one value of type
`A`. Use `pure<Id>` to put a value in and `extract` to read it.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <iostream>
#include <type_traits>

int main() {
    using namespace fp;
    using namespace fp::syntax;

    const auto classify = [](int c) {
        return c <= 0 ? "freezing" : "above freezing";
    };
    const auto report = [](const String& s) { return "Sensor: " + s; };
    const auto classify_reading = fmap(classify);
    const auto report_status = fmap(report);

    const auto reading = pure<Id>(-3);

    // Scala-style method chaining
    auto a = reading.map(classify).map(report).extract();

    // Free functions
    auto b = extract(report_status(classify_reading(reading)));

    // Haskell-style application, right to left
    auto c = extract &= report_status &= classify_reading &= reading;

    // Pipeline, left to right
    auto d = extract((classify_reading | report_status) &= reading);

    // Composition, right to left
    auto e = extract((report_status * classify_reading) &= reading);

    static_assert(std::is_same_v<decltype(a), String>);
    assert(a == b && b == c && c == d && d == e);
    std::cout << a << '\n';
}
```

```text
Sensor: freezing
```

`*` multiplies two integers. With `fp::syntax` in scope, it also composes
two lambdas. The result of `f * g` is a function that runs `g` first.

```cpp
using namespace fp::syntax;

auto f = [](int x) { return x + 1; };
auto g = [](int x) { return x * 5; };

auto n = 10 * 5;  // Multiplication
auto h = f * g;   // Composition

assert(n == 50);
assert(h(10) == 51);  // f(g(10))
```

`&=` plays the role of Haskell’s `$`. All three
[operator forms](docs/operations.md#operators) compute `f(g(x))`.

```cpp
f &= g &= x;    // Apply
(g | f) &= x;   // Pipe left to right
(f * g) &= x;   // Compose right to left
```

`classify` returns a `const char*`. The default functor stores the result
as an owned `String` in `Id<String>`. `report` receives a reference
to that string.

The same conversion works on plain values. For example,
`fp::pack(fp::Tuple{42, "Misha"})` returns a `Tuple<int, String>`.
It also works inside arrays, vectors and pairs. Use value fields in your
own records and let the compiler handle copying, moving and destruction.
See the [Rule of Zero](docs/value-system.md#where-conversion-stops).

**Free functions are the primary interface.** `fmap(classify)` returns a
function you can save, compose or apply to different contexts.
Mixins add method syntax. `.map` delegates to `fmap` and `.extract()`
to `extract`, with no virtual dispatch. [Follow the call](docs/architecture.md) or
[try the error-handling example](docs/user-manual.md#either).

## Install and run

Using FP++ requires [prior written permission](LICENSE).
[Contact Misha Tavkhelidze](mailto:misha.tavkhelidze@gmail.com) to request it.

FP++ is header-only and depends only on the C++ standard library.

1. Copy [`fp/`](fp/) into your project's include directory and place
   [`LICENSE`](LICENSE) alongside `fp.h`.
2. Enable C++20.
3. Include `<fp/fp.h>`.

Save the [complete example](#one-computation-five-ways) as `main.cpp`.
With the headers in `include/fp/`, run

```sh
c++ -std=c++20 -Iinclude main.cpp -o main
./main
```

## Documentation

The guides in [`docs/`](docs/) give human readers and AI agents a
self-contained account of what FP++ does and how it works.

Start with the [user manual](docs/user-manual.md) or explore
[Possible Use Cases](docs/use-cases.md).

| Reference | What you’ll find |
| --- | --- |
| [Value system](docs/value-system.md) | How `cast`, `pack` and constructors turn C++ inputs into owned values. |
| [Type system](docs/type-system.md) | Typeclasses, data types, instances, mixins and laws. |
| [Meta tools](docs/meta-tools.md) | How to inspect types, check functions and replace type arguments. |
| [Operations](docs/operations.md) | Free functions and operators, with signatures and examples. |

[Architecture](docs/architecture.md) traces a call from method syntax to storage.

[Developing FP++](docs/dev/README.md) · [Build](docs/dev/build.md) ·
[Testing](docs/dev/testing.md) · [Storage](docs/dev/storage.md) ·
[Typeclass HOWTO](docs/dev/typeclass-howto.md) · [Styleguide](docs/dev/styleguide.md)

## Inspiration

[Functional Programming in Scala](https://www.amazon.com/dp/1617290653),
[Haskell in Depth](https://www.amazon.com/dp/1617297572),
[Cats](https://typelevel.org/cats/) and
[Cats Effect](https://typelevel.org/cats-effect/).
