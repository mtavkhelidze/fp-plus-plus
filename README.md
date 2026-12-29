<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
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

`WithPure` supplies `Reading` with `pure` and `extract`. `WithFunctor`
supplies method syntax.

```cpp
#include <fp/fp.h>

#include <iostream>
#include <type_traits>

namespace mixins = fp::kernel::mixins;

template <typename A>
struct Reading : mixins::WithPure<Reading<A>>,
                 mixins::WithFunctor<Reading<A>> {};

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
See the [Rule of Zero](docs/type-system.md#where-conversion-stops).

**Free functions are the primary interface.** `fmap(classify)` returns a
function you can save, compose or apply to different contexts.
`|` composes functions from left to right and `&=` applies the result.
`.map` delegates to `fmap` through compile-time inheritance, with no
virtual dispatch. [Follow the call](docs/architecture.md) or
[try the error-handling example](docs/user-manual.md#either).

## Install and run

Use a C++20 compiler and include `<fp/fp.h>`. The library itself needs
only the standard library. Save the program above as `main.cpp`.

```sh
git clone https://github.com/mtavkhelidze/fp-plus-plus.git
c++ -std=c++20 -Ifp-plus-plus main.cpp -o main
./main
```

To install the headers under a prefix with CMake 3.24 or newer, use a
fresh build directory. Turning off tests skips the test dependencies.

```sh
cmake -S fp-plus-plus -B build-fp -DFP_BUILD_TESTING=OFF
cmake --install build-fp --prefix "$PWD/local"
c++ -std=c++20 -Ilocal/include main.cpp -o main
./main
```

### Use FP++ in a CMake project

With `main.cpp` and the `fp-plus-plus/` checkout next to your
`CMakeLists.txt`, the following is a complete consumer project.

```cmake
cmake_minimum_required(VERSION 3.24)
project(weather LANGUAGES CXX)

set(FP_BUILD_TESTING OFF CACHE BOOL "Build FP++ tests")
add_subdirectory(fp-plus-plus)
add_executable(weather main.cpp)
target_compile_features(weather PRIVATE cxx_std_20)
target_link_libraries(weather PRIVATE fp++)
```

```sh
cmake -S . -B build-weather
cmake --build build-weather
./build-weather/weather
```

The `fp++` target supplies the include path. Set C++20 on your own
target. The install step copies the headers and currently supplies no
`find_package` configuration.

## Documentation

The guides in [`docs/`](docs/) are designed to give both human readers
and AI agents a self-contained account of what FP++ does, how to use it
and how it works.

| Guide | Start here when you want to… |
| --- | --- |
| [Possible Use Cases](docs/use-cases.md) | Explore seven applications of functional programming in C++, from compilers to game engines. |
| [User manual](docs/user-manual.md) | Build a pipeline, combine values and handle failure with `Either`. |
| [Operations](docs/operations.md) | Look up a free function, its signature, call syntax and examples. |
| [Typeclasses](docs/typeclasses.md) | Compare `Functor`, `Apply`, `Applicative` and `Monad`, their mixins and laws. |
| [Type system](docs/type-system.md) | Predict stored types and see how FP++ interoperates with the STL. |
| [Architecture](docs/architecture.md) | Follow a public call from a mixin through dispatch to storage. |
| [Typeclass HOWTO](docs/typeclass-howto.md) | Add an instance or introduce a new typeclass and its laws. |
| [Storage](docs/storage.md) | Understand inline and shared storage, copying and the lifetime of extracted values. |
| [Meta tools](docs/meta-tools.md) | Trace type arguments, arrows, rebinding and their callers. |
| [Testing](docs/testing.md) | Run the suite, check expected compilation failures and write executable examples. |
| [Styleguide](docs/styleguide.md) | Follow the project's conventions for headers, concepts, signatures and tests. |

## Inspiration and license

[Functional Programming in Scala](https://www.amazon.com/dp/1617290653),
[Haskell in Depth](https://www.amazon.com/dp/1617297572),
[Cats](https://typelevel.org/cats/) and
[Cats Effect](https://typelevel.org/cats-effect/).

FP++ is distributed under the [MIT License](LICENSE).
