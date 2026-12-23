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
- `Ptr<A>` for a read-only pointer to `A` (`const A*`)
- `Array<A, N>` for a fixed-size `std::array<A, N>`
- `Vector<A>` instead of `std::vector<A>`
- `Matrix<A, Rows, Cols>` for `Array<Array<A, Cols>, Rows>`
- `Tuple<A, B>` instead of `std::tuple<A, B>`
- `Null` is the type of the literal `nullptr`, also known as `std::nullptr_t`.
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

`cast<T>` gives the normalised type of `T` at compile time. A `void`
expression supplies no value, so `cast<void>` is `Nothing`. The expression
`unit()` supplies a value of type `Unit`.

| Input | Normalised to |
| --- | --- |
| `void` or `const void` | `Nothing` |
| `Unit` | `Unit` |
| `decltype(nullptr)` | `Null` |
| Ordinary values with top-level `const` or references | The underlying value type |
| Volatile values, volatile pointers and pointers to volatile data | Rejected at compile time |
| `String`, `char*`, `const char*`, `char[N]` and `const char[N]` | `String` |
| Other raw data pointers `T*` and `const T*` | `Ptr<T>` |
| `T**` | `Ptr<T*>` (`T* const*`) |
| `T***` | `Ptr<T**>` (`T** const*`) |
| `int[N]` or `Array<int, N>` | `Array<int, N>` |
| `int[M][N]` or `Array<Array<int, N>, M>` | `Matrix<int, M, N>` |
| `char[M][N]` or `const char *[M]` | `Array<String, M>` |
| `Array<char, N>` | `Array<char, N>` |
| `Vector<Array<int, N>>` | `Vector<Array<int, N>>` |
| Initializer lists of C strings | `Vector<String>` |
| Other `std::initializer_list<T>` | `Vector<std::remove_const_t<T>>` |
| `std::shared_ptr<T>` | `std::shared_ptr<T>` |
| `std::unique_ptr<T>` rvalue | `std::unique_ptr<T>` |
| `Box<T>` lvalue or rvalue | `T` |
| `std::tuple<Ts...>` | `Tuple<cast<Ts>...>` |
| `Box(a, b)` | `Tuple<cast<A>, cast<B>>` |

Read volatile data into an ordinary value before passing it to FP++.
For a pointer to volatile data, check that the pointer is valid before
reading the pointee.

```cpp
volatile int source = 42;
const int snapshot = source;
auto box = fp::internal::storage::Box(snapshot);
```

#### Raw pointer access

**FP++ protects the stored pointer and its immediate pointee.** `get()`
returns a const reference to the stored pointer. The deduction guide applies
`Ptr<T>` once, even when `T` is itself a pointer. Further dereferences
follow the original C++ type.

```cpp
int value = 1;
int* p = &value;
auto b = fp::internal::storage::Box(&p);  // Box<Ptr<int*>>

// b.get() = nullptr;   // Cannot replace the stored address
// *b.get() = nullptr;  // Cannot reassign p through b
**b.get() = 42;         // Allowed. Changes value to 42.
```

For an `int*` input, `*b.get() = 42` would fail because the integer is the
immediate pointee. For a `const int**` input, the original `const` still
prevents assignment to `**b.get()`.

FP++ copies the address. The owner must keep the pointee alive and can still
modify it through other writable references. A null `int*` stays null and
has type `Ptr<int>`.

#### Character pointers and arrays

For both `char*` and `const char*`, FP++ copies the text up to the first
null character, just as `std::string` does. Non-null pointers and arrays of
unknown bound require a terminator. FP++ treats a null character pointer as
an empty `String`. A bare `nullptr` has type `Null`.

For a built-in `char[N]`, the first null or the array bound ends the string.
An `Array<char, N>` keeps all `N` characters.

#### Collections

`Array<T, N>` has a fixed size. `Vector<T>` can grow. Both provide random
access. FP++ preserves each fixed dimension when it copies an array into
storage. A built-in character buffer counts as one string.

`Matrix<T, Rows, Cols>` is an array of rows. For example, `int[2][3]`
becomes `Matrix<int, 2, 3>`, with the last element at `[1][2]`. Built-in
arrays and `std::array` can be mixed at any depth.

Use `Vector<Array<int, 3>>` for a variable number of three-element rows,
`Array<Vector<int>, 2>` for two variable-length rows, and
`Vector<Vector<int>>` when both sizes are dynamic.

#### Smart pointers and tuples

The box stores the smart pointer itself. A named `shared_ptr` shares ownership
with the box. Pass a named `unique_ptr` with `std::move` to transfer ownership.
Once boxed, constructing or assigning another box from `std::move(box)`
shares the stored value and leaves the source box unchanged.
For a null smart pointer, `box.empty()` is false and `box.get() == nullptr`.

Tuples normalise their elements recursively. An empty box anywhere in the
tuple makes the result empty. FP++ checks this before moving any elements.
Arrays of tuples keep the tuple elements as supplied.

```cpp
Box(Tuple{42, "hello", std::initializer_list{1, 2, 3}})
// → Box<Tuple<int, String, Vector<int>>>
//          int   ↑       ↑
//        const char* → String
//        initializer_list<int> → Vector<int>
```

The C++20 deduction guides in [box.h](fp/internal/storage/box.h) choose the
stored type. The constructor uses that type to convert the input.
The [cast checklist](listcasts.md) tracks each distinct `@cast` mapping.
[cast.cpp](test/src/internal/meta/cast.cpp) uses one test per deduction rule,
with a separate `static_assert` for each input variation. For example, `void`
and `const void` share a test. Checks specific to `Box` and runtime tests
belong in [box.cpp](test/src/internal/storage/box.cpp).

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
