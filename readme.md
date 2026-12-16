<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

`FP++`: C++20 Functional Library
---
FP the hell out of C++

---

`FP++` is header-only library: all it needs to do is done at compile time and
doesn't involve runtime type resolution, function calls or, God forbid, vtable
lookups.

`FP++` allows you to use existing or build your own typeclasses as lego pieces
like there is no tomorrow. Think of Scala Cats but in C++.

### TL;DR

Have a look at:

- `test/src/syntax/operators.cpp` — `|`, `*`, `&=` operators in action
- `test/src/kernel/ops/compose.cpp` — right-to-left function composition
- `test/src/kernel/ops/pipe.cpp` — left-to-right function pipelines
- `test/src/core/functor.cpp` — lifting morphisms into type constructors

### Types

`FP++` owns the types that appear **inside `F<A>`** — both the type constructor
`F` and the value type `A` are `FP++` types. Everything else is normal C++.

In practice this means:

- `String` instead of `std::string`
- `Vector<A>` instead of `std::vector<A>`
- `Matrix<A>` for `Vector<Vector<A>>`
- `Tuple<A, B>` instead of `std::tuple<A, B>`
- `Unit` has a single value, written `unit()` in FP++ and `()` in Haskell and
  Scala. It carries no information. For example, `discard` replaces a
  functor's contents with `unit()` and preserves its structure.

Outside of
`F<A>` — function signatures, local variables, interop boundaries — normal C++
types apply. There are no wrappers, no boxing, no conversion cost:
`String` is `std::string`, `Vector<A>` is
`std::vector<A>`. The aliases exist for consistency and readability, not for
abstraction.

`FP++` also normalises C++ types automatically — references, const, pointers,
arrays, and smart pointers are all handled transparently. Normalisation happens
at the storage boundary: whatever you put in, an
`FP++` type comes out.

`cast<T>` uses the type that `Box` deduces for an input of type `T`.
For `void`, it uses the empty box's `kind`, `Nothing`. The compiler determines
the type without constructing a box.

| Input | Normalised to |
| --- | --- |
| `void`, `Box()` or `Box<void>()` | `Nothing` |
| Ordinary values with top-level `const` or references | The underlying value type |
| Volatile values, volatile pointers and pointers to volatile data | Rejected at compile time |
| `char*`, `const char*`, `char[N]` and `const char[N]` | `String` |
| Other raw pointers | The same pointer type, preserving pointee qualifiers |
| Arrays and initializer lists of C strings | `Vector<String>` |
| `char*[M][N]`, `const char*[M][N]` and `char[M][N][K]` | `Matrix<String>` |
| `int[M][N]` and `Array<Array<const int, N>, M>` | `Matrix<int>` |
| `int[M][N][K]` and `Array<Array<Array<int, K>, N>, M>` | `Matrix<Array<int, K>>` |
| Other `T[N]`, `std::array<T, N>` and `std::initializer_list<T>` | `Vector<std::remove_const_t<T>>` |
| `std::shared_ptr<T>` | `std::shared_ptr<T>` |
| `std::unique_ptr<T>` rvalue | `std::unique_ptr<T>` |
| `Box<T>` lvalue or rvalue | `T` |
| `std::tuple<Ts...>` | `Tuple<cast<Ts>...>` |
| `Box(a, b)` | `Tuple<cast<A>, cast<B>>` |

`Box()` deduces `Box<Nothing>`. Both `Box<Nothing>()` and `Box<void>()` are
empty. `Box<int>()` is also empty and keeps its type `int`.
`Box(unit())` holds a `Unit` value.

Read volatile data into an ordinary value before passing it to FP++.
For a pointer to volatile data, check that the pointer is valid before
reading the pointee.

```cpp
volatile int source = 42;
const int snapshot = source;
auto box = fp::internal::storage::Box(snapshot);
```

C string pointers need a terminating null. For a built-in character array,
the first null or the array bound ends the string. This also applies to each
row of `char[M][N]`. A `std::array<char, N>` becomes `Vector<char>`.

FP++ normalises up to two dimensions of built-in arrays, `Array` and
initializer lists. One dimension produces a `Vector`. Two produce a
`Matrix`, whose rows can have different lengths. Further dimensions keep
their fixed sizes. The box owns any remaining built-in arrays as `Array`
values. Existing vectors keep their element types, so `Vector<Array<int, N>>`
stays unchanged. An array of pointers such as `int*[M]` produces `Vector<int*>`.

The box stores the smart pointer itself. A named `shared_ptr` shares ownership
with the box. Pass a named `unique_ptr` with `std::move` to transfer ownership.
Once boxed, constructing or assigning another box from `std::move(box)`
shares the stored value and leaves the source box unchanged.
For a null smart pointer, `box.empty()` is false and `box.get() == nullptr`.

For a null `char*` or `const char*` pointer `p`, `Box(p)` holds an empty
`String`. To preserve the null pointer itself, use `Box<char*>(p)` or
`Box<const char*>(p)` explicitly. A bare `Box(nullptr)` holds `std::nullptr_t`.

Tuples normalise their elements recursively.

```cpp
Box(Tuple{42, "hello", std::initializer_list{1, 2, 3}})
// → Box<Tuple<int, String, Vector<int>>>
//          int   ↑       ↑
//        const char* → String
//        initializer_list<int> → Vector<int>
```

The `@cast` rules in [box.h](fp/internal/storage/box.h) have examples in two
test suites. [cast.cpp](test/src/internal/meta/cast.cpp) checks the public
`fp::cast` alias at compile time. [box.cpp](test/src/internal/storage/box.cpp)
checks `Box` type deduction, stored values, empty boxes, ownership and lifetime.

### Architecture

Legend:

| Item            | I.e.                                                |
| --------------- | --------------------------------------------------- |
| TypeClass       | `Functor<F>`, `Applicative<F>`, `Monad<F>`          |
| Static Method   | `Functor::map`, `Applicative::ap`, `Monad::flatMap` |
| Free Function   | `fmap`, `pure`, `flatMap`                           |
| Free Derivative | `as`, `discard`, `fproduct`                         |
| Instance Method | `fa.map`, `fa.as`, `fa.flatMap`                     |

```mermaid
flowchart LR
    TC["TypeClass"]
    SM["Static Method"]
    FF["Free Function"]
    D["Free Derivative"]
    IM["instance Method"]
    TC -->|" specialisation point "| SM
    SM -->|" static dispatch "| FF
    D -->|" uses "| FF
    subgraph " "
        IM -->|" delegates to "| FF
        IM -->|" delegates to "| D
    end
```

**The rule**: every layer is happy to delegate. Nothing is reimplemented.

| Layer                     | Lives in            | Role                                                 |
| ------------------------- | ------------------- | ---------------------------------------------------- |
| typeclass                 | `fp/core/`          | ground truth, static, specialisable                  |
| core free function        | `fp/kernel/ops/`    | curried, `F` deduced, composable                     |
| derivative free functions | `fp/kernel/ops/`    | built from core free, never touch typeclass directly |
| instance methods          | `fp/kernel/mixins/` | sugar, delegate to free functions                    |

### Typeclass HOWTO

`FP++` typeclasses are assembled from independent lego pieces. To add a new
typeclass
`TC` to the hierarchy:

| Piece                     | Location                     | Role                                                                   |
| ------------------------- | ---------------------------- | ---------------------------------------------------------------------- |
| `TC<F>::method`           | `fp/core/tc.h`               | Ground truth. Static, specialisable per concrete type.                 |
| `method` free function    | `fp/kernel/ops/method.h`     | Curried, `F` deduced from `fa`. Delegates to `TC<F>::method`.          |
| `TCLaws`                  | `fp/laws/tc_laws.h`          | Reusable law definitions, property-tested with RapidCheck.             |
| `IsTC<F>`                 | `fp/kernel/traits/is_tc.h`   | Type constructor concept. Does `TC<F>::method` work?                   |
| `HasMethod<FA>`           | `fp/kernel/traits/is_tc.h`   | Instance concept. Does `fa.method()` exist?                            |
| derivative free functions | `fp/kernel/ops/`             | Built from the core free function. Never touch the typeclass directly. |
| `WithTC<FA>`              | `fp/kernel/mixins/with_tc.h` | CRTP mixin. Wires instance methods, delegates to free functions.       |

Each piece is independent — a concrete type opts into each mixin explicitly:

```cpp
template <typename A>
struct Option
    : WithPure<Option<A>>        // ::pure; unwrap with extract(fa)
    , WithFunctor<Option<A>>     // .map(), .as(), .discard(), .fproduct()
    , WithApplicative<Option<A>> // .ap()
    , WithMonad<Option<A>> {};   // .flatMap(), .flatten()
```

The typeclass (`TC<F>::method`) and the mixin (`WithTC`) are separate by
design — free functions work on any type satisfying `IsTC<F>`, regardless of
whether
`WithTC` is mixed in.

Each typeclass exposes two concept levels:

- `Is<TC><F>` — type constructor level: `IsFunctor<Option>`,
  `IsApplicative<Either>`
- `Has<Method><FA>` — instance level: `HasMap<Option<int>>`,
  `HasAp<Either<int>>`

Derived instance methods (`as`, `discard`,
`fproduct`, ...) have no concept — their presence is guaranteed by
`Has<Method>`. If `HasMap<FA>` holds, `as`,
`discard`, and `fproduct` are available without additional checks.

### Usage

Place `fp` somewhere in your include path and use it with `#include <fp/fp.h>`
and `using namespace fp` in your C++ source file. Something like:

```bash
g++ -I/path/to/dir/with/fp/in/it -o main main.cpp -std=c++20 -g
```

### Documentation

Documentation is _incomplete_. Several directories contain specialised `readme`
files, but the best way to understand how things work is to read sources in
`test/src`. Tests as documentation, so to speak.

#### Requirements

`FP++` requires a C++20-compliant compiler. It makes heavy use of C++20
features:

- **Concepts** — to constrain template parameters
- **Template specialisation and CRTP** — for zero-cost polymorphism
- **Deduction guides** — for ergonomic type inference
- **`constexpr` and `inline constexpr`** — for compile-time computation

Minimum compiler versions:

- Clang 14+
- GCC 12+

#### Library Development

If you are building on top of
`FP++`, the internal meta and storage utilities are available via their
namespaces:

```cpp
using namespace fp::internal::meta;
using namespace fp::internal::storage;
```

No additional headers needed — `#include <fp/fp.h>` exposes everything.

#### Building and Testing

Building with CMake requires version 3.24 or later.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

All tests compile with debug symbols (`-g`). The default build and CTest run
the ordinary test suite. To build and run an instrumented version on demand,
choose one of these targets in the same build directory.

```bash
cmake --build build --target asan
cmake --build build --target coverage
```

The `asan` target runs the suite with AddressSanitizer. To also use it for
regular CTest runs, configure with `-DFP_ENABLE_ASAN=ON` (default `OFF`).

The `coverage` target builds a separate Clang-instrumented executable, runs it
with fresh profiles, and prints coverage for `fp/`. On macOS it uses Xcode's
`llvm-profdata` and `llvm-cov`. Open `build/coverage/index.html` for annotated
source. Coverage can omit uninstantiated templates.

`cmake --build build --target clean` removes test executables, object files,
profiles, and reports while retaining configuration and installed dependencies.

Tests are enabled by default. The first configuration initializes the pinned
vcpkg submodule if needed and bootstraps the tool if it is missing. The
[test manifest](test/vcpkg.json) lists GoogleTest and RapidCheck. Subsequent
configurations reuse installed packages without fetching a newer vcpkg revision.

For a library-only build, use a separate build directory so CMake does not
reuse a cached test toolchain. This configuration needs neither Git nor vcpkg.

```bash
cmake -S . -B build/library -DFP_BUILD_TESTING=OFF
```

To update the vcpkg checkout and refresh the test dependencies explicitly, run

```bash
cmake --build build --target vcpkg-update
```

Review the resulting submodule change and commit the new revision to share it
with other checkouts. Use a fresh build directory when migrating from classic
vcpkg to manifest mode.

### License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file
for details.

### Inspired By

- [*Functional Programming in Scala, Second
  Edition*](https://www.amazon.com/dp/1617290653) by Paul Chiusano and Rúnar
  Bjarnason
- [*Haskell in Depth*](https://www.amazon.com/dp/1617297572) by Vitaly
  Bragilevsky
- [*Cats*](https://typelevel.org/cats/) & [*Cats
  Effect*](https://typelevel.org/cats-effect/)
