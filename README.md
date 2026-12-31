<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# FP++

**FP the hell out of C++**

> **Draft**

FP++ is a header-only C++20 library for functional programming, inspired
by Scala and [Cats](https://typelevel.org/cats/). Free functions such as
`fmap` and `ap` use typeclasses to select an implementation at compile time.

For example, the same `fmap` pipeline works with a user-defined
`Reading<int>` and FP++'s `Either<String, int>`.

```cpp
auto describe = fmap(classify) | fmap(report);

auto local  = describe(reading);
auto remote = describe(right<String>(-3));
auto failed = describe(left<int>("offline"));
```

For `Reading` and `Right`, the pipeline applies `classify` and then
`report` to the stored value. For `Left`, it preserves the error
`"offline"` without calling either function.

## One computation, three ways

`Reading` uses the default `Pointed` instance for construction, defines
`extract` for access and adds `.map()` through `WithFunctor`.

```cpp
#include <fp/fp.h>

#include <iostream>
#include <type_traits>

namespace mixins = fp::kernel::mixins;

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>>,
                 mixins::WithFunctor<Reading<A>> {
    static auto extract(const Reading& fa) -> const A& { return fa.get(); }
};

int main() {
    using namespace fp;
    using namespace fp::syntax;

    const auto reading = pure<Reading>(-3);
    const auto classify = [](int c) {
        return c <= 0 ? "freezing" : "above freezing";
    };
    const auto report = [](const String& s) { return "Sensor: " + s; };

    // Free functions
    auto a = fmap(report)(fmap(classify)(reading));

    // Operators
    auto b = (fmap(classify) | fmap(report)) &= reading;

    // Instance methods
    auto c = reading.map(classify).map(report);

    static_assert(std::is_same_v<decltype(a), Reading<String>>);
    std::cout << extract(a) << '\n'
              << extract(b) << '\n'
              << extract(c) << '\n';
}
```

```text
Sensor: freezing
Sensor: freezing
Sensor: freezing
```

`classify` returns a `const char*`. The default functor stores the result
as an owned `String` in `Reading<String>`. `report` receives a reference
to that string.

The same conversion works on plain values. For example,
`fp::pack(fp::Tuple{42, "Misha"})` returns a `Tuple<int, String>`.
It also works inside arrays, vectors and pairs. Use value fields in your
own records and let the compiler handle copying, moving and destruction.
See the [Rule of Zero](docs/value-system.md#where-conversion-stops).

**Free functions are the primary interface.** `fmap(classify)` returns a
function you can save, compose or apply to different contexts.
`|` composes functions from left to right and `&=` applies the result.
`.map` delegates to `fmap` through compile-time inheritance, with no
virtual dispatch. [Follow the call](docs/architecture.md) or
[try the error-handling example](docs/user-manual.md#either).

## Install and run

Using FP++ requires [prior written permission](LICENSE).
[Contact Misha Tavkhelidze](mailto:misha.tavkhelidze@gmail.com) to request it.

FP++ is header-only and depends only on the C++ standard library.

1. Copy [`fp/`](fp/) into your project's include directory and place
   [`LICENSE`](LICENSE) alongside `fp.h`.
2. Enable C++20.
3. Include `<fp/fp.h>`.

Save the example above as `main.cpp`. With the headers in `include/fp/`, run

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
