<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Testing FP++

> **Draft**

[FP++](../README.md) · [Styleguide](styleguide.md) ·
[Compile-failure suite](#compile-failure-suite)

An FP++ test should answer a reader's question. What can I pass to this
function? What type comes back? What value does it contain? What happens if
I try the wrong type?

The [operation tests](../test/src/kernel/ops/) are a good place to start.
The [operations reference](operations.md) describes the signatures.

## Run the tests

Run these commands from the repository root. The examples use a
single-configuration build, a C++20 compiler and CMake 3.24 or later.
The compile-failure runner also needs Bash, `find` and `awk`.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

`FP_BUILD_TESTING` defaults to `ON`. On first configuration, CMake initializes
the pinned vcpkg submodule with Git if necessary and bootstraps vcpkg if
missing. The [test manifest](../test/vcpkg.json) requests GoogleTest and
RapidCheck. Use a fresh build directory when switching from classic vcpkg
or from a library-only build. The regular build includes debug symbols
and treats warnings as errors.

### Run the regular suite with CTest

CTest registers **one** test named `fp++` for the whole GoogleTest binary.
Run it with verbose output to see individual GoogleTest results.

```bash
ctest --test-dir build -V
```

Run the [compile-failure suite](#compile-failure-suite) separately. The
[`failure` target](../cmake/failure.cmake) invokes the runner with the
configured C++ compiler. It works before building the regular binary.

```bash
cmake --build build --target failure
```

### Select individual GoogleTest cases

After a successful build, pass a filter to the binary. CTest cannot select
a case inside it. Quote the filter so the shell leaves wildcards alone.

```bash
build/test/fp++_test --gtest_list_tests
build/test/fp++_test \
    --gtest_filter='Kernel_Ops_Fmap.cstring_normalised_to_string'
build/test/fp++_test --gtest_filter='Data_Either*.*'
build/test/fp++_test --gtest_filter='Core_Functor_Laws.*'
build/test/fp++_test \
    --gtest_filter='Internal_Meta_*.*:fp_cast.*:fp_pack.*:Internal_Storage_*.*'
```

The last command includes `fp_cast`, `fp_pack` and both storage backends. Filters
select which tests run. Every `static_assert` in a compiled test source
is checked when the compiler processes it, regardless of the filter.

## Write a test that teaches

Start with the smallest useful call. Here's a standalone GoogleTest case
using the project's [test fixtures](../test/include/fp_test.h).

```cpp
#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>

#include <type_traits>

TEST(Kernel_Ops_Fmap, stores_the_label_as_an_owned_string) {
    using fp::test::StructWithPure;
    const auto reading = fp::pure<StructWithPure>(-3);
    const auto label = [](int c) { return c <= 0 ? "freezing" : "warm"; };

    auto result = fp::fmap(label)(reading);

    static_assert(std::is_same_v<decltype(result), StructWithPure<fp::String>>);
    EXPECT_EQ(fp::extract(result), "freezing");
}
```

The lambda returns a `const char*`. The assertion names the concrete type
that the reader should expect. The value check exercises construction,
mapping and extraction. A check against `StructWithPure<fp::cast<const char*>>`
would let the test pass even if the cast rule itself changed.

Choose a name that states the behaviour. Keep one rule per test, with a
separate assertion for each useful input variation. For a reusable operation,
apply the same partially applied function twice. For a branch that skips a
callback, check that the callback didn't run.

### Choose the right place

| Question | Example |
| --- | --- |
| What does a free operation accept and return? | [fmap](../test/src/kernel/ops/fmap.cpp) |
| Can a user call the method? Can a custom instance omit `pure`? | [WithFunctor](../test/src/kernel/mixins/with_functor.cpp) |
| Does the typeclass implementation obey its laws? | [Functor](../test/src/core/functor.cpp) |
| What does a concrete data type do on each branch? | [Either](../test/src/data/either.cpp) |
| Which function does an operator express? | [Operators](../test/src/syntax/operators.cpp) |
| Which types satisfy a predicate, and which overload wins? | [Array concepts](../test/src/internal/meta/array.cpp) |
| Which type does deduction select? | [Cast mappings](../test/src/internal/meta/cast.cpp) |
| Can each field be copied or moved? | [Packing constraints](../test/src/internal/meta/packing.cpp) |
| How are values and their fields converted? | [Packing](../test/src/internal/pack.cpp) |
| Which storage class does a payload use? | [Backend](../test/src/internal/storage/backend.cpp) |
| What gets copied, shared or kept alive? | [StorageBox](../test/src/internal/storage/box_storage.cpp) |

Add regular sources to `TEST_SRC` in
[test/CMakeLists.txt](../test/CMakeLists.txt).
The test targets define `FP_PLUS_PLUS_TESTING`, which exposes the laws
through `<fp/fp.h>`. The fixtures
provide small constructors such as `StructWithPure` and `StructMonad`.
For an isolated meta test, prefer a local declaration like
`template <typename A> struct F;` when only the type matters.

### Compile-time contracts

Use `static_assert` and `std::is_same_v` for exact results, including references,
qualifiers and array bounds. A predicate returning `false` is a valid program.
Keep checks such as `static_assert(!is_fixed_array<int*>);` in the regular
suite. Exercise overload selection as well as truth values when the ordering
of constraints matters. See the [styleguide](styleguide.md).

For a public conversion, put the same `// @cast` mapping beside the deduction
rule in [cast.h](../fp/internal/meta/cast.h) and the test in
[cast.cpp](../test/src/internal/meta/cast.cpp). Group spellings of the same
rule together. Follow up with a construction test for conversions that
change ownership, move elements or depend on the input's lifetime.

### Laws and generated inputs

Express a law in [fp/laws](../fp/laws/) using the free operations a user
would call. A direct static call can test a specialisation in isolation.
Use the public operation in the law so it exercises dispatch as well.

Include GoogleTest before the RapidCheck adapter. This property exercises
identity on generated strings.

```cpp
#include <fp/fp.h>
#include <fp_test.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

RC_GTEST_PROP(Core_Functor_Laws, identity_on_strings, ()) {
    using fp::test::StructWithPure;
    auto text = *rc::gen::arbitrary<fp::String>();
    auto fa = fp::pure<StructWithPure>(text);
    RC_ASSERT(fp::laws::FunctorLaws<StructWithPure>::identity(fa));
}
```

The [identity law](../fp/laws/functor_laws.h) compares the extracted
values before and after `fmap(identity)`. It assumes an extractable unary
context with comparable values. A custom functor may need a different way
to observe equality. Include inline and boxed values where relevant, and
let composition change types so mistakes in argument order become visible.
Operations can have their own properties too, as in
[pipe](../test/src/kernel/ops/pipe.cpp) and
[compose](../test/src/kernel/ops/compose.cpp).

## Compile-failure suite

Put each expression that **must fail to compile** in its own `.cpp` under
[test/failure](../test/failure/), following the source directory layout.
The [zero-index test](../test/failure/internal/meta/applied/zero_position.cpp)
documents the one-based indexing of `type_arg`.

```cpp
#include <fp/fp.h>

using fp::internal::meta::applied::type_arg;

template <typename...>
struct F;

using A = type_arg<F<int>, 0>;  // @fail constraint
```

The [runner](../test/failure/fail.sh) compiles in C++20 syntax-only mode.
It requires one marker and one error. Choose a short, distinctive fragment
of the diagnostic. An echo of the source line cannot satisfy the match.

- Use `@fail` for an error on the marked line. The error itself must
  contain the literal text following the marker.
- Use `@fail-note` to match a failed constraint such as `is_non_volatile` in the
  [volatile reference test](../test/failure/internal/meta/cast/volatile_reference.cpp).
  The diagnostic must identify the marked use even when the error occurs
  in a header. The runner counts GCC's deduction failure heading and
  the ensuing error as one failure.

Run the suite without CMake, GoogleTest or vcpkg. The runner accepts one
directory or file relative to `test/failure/` and defaults to `CXX=c++`.

```bash
test/failure/fail.sh
test/failure/fail.sh internal/meta/applied
CXX=clang++ test/failure/fail.sh internal/meta/applied/zero_position.cpp
```

The runner discovers cases recursively on each run.
Keep them out of `TEST_SRC`. The build excludes
them from the regular binaries, clang-tidy and Cppcheck.

## Sanitizers and coverage

With a compiler that supports AddressSanitizer, use the on-demand target
or enable it for the regular test binary.

```bash
cmake --build build --target asan

cmake -S . -B build/asan -DFP_ENABLE_ASAN=ON
cmake --build build/asan
ctest --test-dir build/asan --output-on-failure
```

`FP_ENABLE_ASAN` defaults to `OFF`. In that configuration `asan` builds
and runs a separate executable.

For Clang and Apple Clang, the [coverage target](../cmake/coverage.cmake)
builds a separate instrumented executable, replaces the previous profiles,
runs the suite and reports coverage of `fp/`.

```bash
cmake --build build --target coverage
```

Open `build/coverage/index.html` for annotated source. Apple Clang uses
`xcrun` to locate `llvm-profdata` and `llvm-cov`. Other Clang builds look
for them on the command path. Runtime coverage can omit uninstantiated
templates. Review assertions and failure cases separately.

## Build maintenance

`cmake --build build --target clean` removes generated test binaries,
object files and coverage output. It retains configuration and installed
dependencies.

To deliberately advance the pinned vcpkg revision, run
`cmake --build build --target vcpkg-update`. This updates the submodule,
bootstraps the tool and reconfigures the build. Review the submodule change
before committing it. Ordinary test runs use the pinned revision.
