<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Testing FP++

> **Draft**

[Development](README.md) · [Build](build.md) · [Styleguide](styleguide.md)

A test documents one rule. Show the call, its exact result type and its
value. See the [operation tests](../../test/src/kernel/ops/) alongside
the [signatures](../operations.md).

## Run the tests

[Configure and build](build.md#configure-the-test-build) once. Run these
commands from the repository root.

### Run the regular suite with CTest

```sh
ctest --test-dir build --output-on-failure
ctest --test-dir build -V
```

CTest registers a single test, `fp++`, for the GoogleTest binary. Use
`-V` to see individual results.

### Run compile failures separately

```sh
cmake --build build --target failure
```

The [failure target](../../cmake/failure.cmake) runs the
[compile-failure suite](#compile-failure-suite) with the configured C++
compiler. It needs Bash, `find` and `awk` and can run immediately after
configuration.

### Select individual GoogleTest cases

Pass a quoted filter directly to the binary.

```bash
build/test/fp++_test --gtest_list_tests
build/test/fp++_test \
    --gtest_filter='Kernel_Ops_Fmap.stores_the_label_as_an_owned_string'
build/test/fp++_test --gtest_filter='Data_Either*.*'
build/test/fp++_test --gtest_filter='Core_Functor_Laws.*'
build/test/fp++_test \
    --gtest_filter='Internal_Meta_*.*:fp_cast.*:fp_pack.*:Internal_Storage_*.*'
```

Filters affect runtime tests only. The compiler checks every `static_assert`
during the build.

## Write a test that teaches

Name the function you start with and the function the operation returns.
Apply the same function to two inputs to show reuse.

```cpp
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

TEST(Kernel_Ops_Fmap, stores_the_label_as_an_owned_string) {
    using namespace fp;

    auto mk_label = [](int c) -> const char* {
        return c <= 0 ? "freezing" : "warm";
    };
    auto apply_label = fmap(mk_label);

    auto reading = pure<Id>(-3);
    auto result = apply_label(reading);

    static_assert(std::is_same_v<decltype(result), Id<String>>);
    EXPECT_EQ(extract(result), "freezing");
    EXPECT_EQ(extract(apply_label(pure<Id>(15))), "warm");
}
```

`mk_label` takes an `int`. [`fmap`](../operations.md#lifting-a-function)
turns it into `apply_label`, which can label any number of readings.
Assert `Id<String>` explicitly. Using `cast<const char*>` in the expected
type would hide a regression in the [conversion rule](../value-system.md#cast-reference).

For a branch that skips a callback, check that the callback never ran.

### Choose the right place

| Question | Example |
| --- | --- |
| Which instances satisfy `is_*`? Do the defaults obey the laws? | [Functor](../../test/src/core/functor.cpp) |
| What does each stage of a free call accept and return? | [fmap](../../test/src/kernel/ops/fmap.cpp) |
| Does `has_*` detect the method? Does it agree with the free call? | [WithFunctor](../../test/src/kernel/mixins/with_functor.cpp) |
| How do the defaults work together? | [Id](../../test/src/data/id.cpp) |
| What does a concrete data type do on each branch? | [Either](../../test/src/data/either.cpp) |
| Which function does an operator express? | [Operators](../../test/src/syntax/operators.cpp) |
| Which types satisfy a predicate, and which overload wins? | [Array concepts](../../test/src/internal/meta/array.cpp) |
| Which type does deduction select? | [Cast mappings](../../test/src/internal/meta/cast.cpp) |
| Can each field be copied or moved? | [Packing constraints](../../test/src/internal/meta/packing.cpp) |
| How are values and their fields converted? | [Packing](../../test/src/internal/pack.cpp) |
| Which backend does a value type select? | [Backend](../../test/src/internal/storage/backend.cpp) |
| What gets copied, shared or kept alive? | [StorageBox](../../test/src/internal/storage/box_storage.cpp) |

Add regular sources to `TEST_SRC` in
[test/CMakeLists.txt](../../test/CMakeLists.txt).
The test targets define `FP_PLUS_PLUS_TESTING`, which exposes the laws
through `<fp/fp.h>`.

### Choose a fixture

Use [`Id`](../type-system.md#id-as-the-reference-for-defaults) for ordinary
calls and default laws. Keep the [`Id` test](../../test/src/data/id.cpp)
to a short example that combines the defaults.

Use a [fixture](../../test/include/fixtures.h) to isolate a specific rule.

- `NoMethods<A>` supplies storage without method mixins. Use it to show
  that a free operation works even when the method is absent.
- `F<...>` carries type arguments alone.
- `MoveOnly` and `Immovable` test ownership constraints.
- Keep a custom instance or a specific mixin combination local to its test.

Test behaviour once through the free operation. In the mixin test, check
method availability and compare both calls on the same input.

### Compile-time contracts

Use `static_assert` and `std::is_same_v` for exact results, including references,
qualifiers and array bounds. A predicate returning `false` is a valid program.
Keep checks such as `static_assert(!is_fixed_array<int*>);` in the regular
suite. Exercise overload selection as well as truth values when the ordering
of constraints matters. See the [styleguide](styleguide.md).

For a public conversion, put the same `// @cast` mapping beside the deduction
rule in [cast.h](../../fp/internal/meta/cast.h) and the test in
[cast.cpp](../../test/src/internal/meta/cast.cpp). Group spellings of the same
rule together. Follow up with a construction test for conversions that
change ownership, move elements or depend on the input's lifetime.

### Laws and generated inputs

Write [laws](../../fp/laws/) using public operations to exercise dispatch.
Include GoogleTest before the RapidCheck adapter. This property checks
identity on generated strings.

```cpp
#include <fp/fp.h>
#include <gtest/gtest.h>
#include <rapidcheck/gtest.h>

RC_GTEST_PROP(Core_Functor_Laws, identity_on_strings, ()) {
    auto text = *rc::gen::arbitrary<fp::String>();
    auto fa = fp::pure<fp::Id>(text);
    RC_ASSERT(fp::laws::FunctorLaws<fp::Id>::identity(fa));
}
```

The [law checks](../type-system.md#laws) compare extracted values. For
`Id`, that covers the whole result. For a specialised instance, compare
all observable state. The [`Either` tests](../../test/src/data/either.cpp)
check both the branch and the value, even when the two types coincide.

Vary intermediate types in composition. Bound generated inputs when
arithmetic such as squaring could overflow.

Operations can have their own properties too, as in
[pipe](../../test/src/kernel/ops/pipe.cpp) and
[compose](../../test/src/kernel/ops/compose.cpp).

## Compile-failure suite

Put each expression that **must fail to compile** in its own `.cpp` under
[test/failure](../../test/failure/), following the source directory layout.
The [zero-index test](../../test/failure/internal/meta/applied/zero_position.cpp)
documents the one-based indexing of `type_arg`.

```cpp
#include <fp/fp.h>

using fp::internal::meta::applied::type_arg;

template <typename...>
struct F;

using A = type_arg<F<int>, 0>;  // @fail constraint
```

The [runner](../../test/failure/fail.sh) compiles in C++20 syntax-only mode.
It requires one marker and one error. Choose a short, distinctive fragment
of the diagnostic. An echo of the source line cannot satisfy the match.

- Use `@fail` for an error on the marked line. The error itself must
  contain the literal text following the marker.
- Use `@fail-note` to match a failed constraint such as `is_non_volatile` in the
  [volatile reference test](../../test/failure/internal/meta/cast/volatile_reference.cpp).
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
Keep them out of `TEST_SRC`.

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

For Clang and Apple Clang, the [coverage target](../../cmake/coverage.cmake)
builds a separate instrumented executable, replaces the previous profiles,
runs the suite and reports coverage of `fp/`.

```bash
cmake --build build --target coverage
```

Open `build/coverage/index.html` for annotated source. Apple Clang uses
`xcrun` to locate `llvm-profdata` and `llvm-cov`. Other Clang builds look
for them on the command path. Runtime coverage can omit uninstantiated
templates. Review assertions and failure cases separately.
