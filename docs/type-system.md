<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Type system

> **Draft**

What type will `pure<F>(x)` put inside `F`? For a string literal, the answer
is `String`. For an array of three integers, it's `Array<int, 3>`. For a
pointer to an integer, it's `Ptr<int>`. In each case, the reading owns
the value of the selected type.

[Free functions](operations.md) connect two decisions. The type system
chooses the payload type. The implementation of `F` decides how to keep a
value of that type alive. The difference is visible even with a few bytes
of text.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <concepts>
#include <initializer_list>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>>,
                 fp::kernel::mixins::WithFunctor<Reading<A>> {};

int main() {
    char label[] = "warm";
    const char* input = label;
    auto inferred = fp::pure<Reading>(input);
    auto pointer = Reading<const char*>::pure(input);

    static_assert(std::same_as<decltype(inferred), Reading<fp::String>>);
    static_assert(std::same_as<decltype(pointer), Reading<const char*>>);

    input = nullptr;
    label[0] = 'W';
    assert(fp::extract(inferred) == "warm");
    assert(fp::extract(pointer) == &label[0]);
    assert(fp::extract(pointer)[0] == 'W');
}
```

The free factory infers `String` and the reading owns a copy of the
characters. The explicit `Reading<const char*>` owns a copy of the
pointer value. Reassigning `input` leaves the stored address unchanged.
Keep the buffer alive while reading through that address.
The remaining examples fit inside `main` above.

## Choosing a payload

1. [`pure<F>`](../fp/kernel/ops/pure.h) deduces the input type `T`,
   computes `A = fp::cast<T>` and checks `HasPure<F<A>>`.
2. It forwards the original value to `F<A>::pure`. In `Reading<A>`,
   [`WithPure`](../fp/kernel/mixins/with_pure.h) selects the
   [storage strategy](storage.md) for `A` at compile time.
3. [`extract`](../fp/kernel/ops/extract.h) returns `const A&` for this
   instance. The lifetime of the reference depends on the stored value.

[`fmap`](../fp/kernel/ops/fmap.h) also connects type deduction to storage.
It checks the arrow and the functor before dispatching. The
[generic functor](../fp/core/functor.h) obtains the exact result type `B`
of the arrow and calls `F<cast<B>>::pure` with the result. An arrow can
return a C string while its caller receives an owned `String`.

```cpp
auto classify = [](int c) { return c <= 0 ? "freezing" : "above freezing"; };
auto status = fp::fmap(classify)(fp::pure<Reading>(-3));
static_assert(std::same_as<decltype(status), Reading<fp::String>>);
assert(fp::extract(status) == "freezing");
```

Specialised instances can supply their own construction path. For example,
[`Either`](../fp/data/either.h) stores one of two branches and exposes
its value through `fold`. See the [user manual](user-manual.md) for
working with those branches.

## Types and STL interoperability

The [type definitions](../fp/data/types.h) live in `fp::data`. Including
`<fp/fp.h>` makes these names available through `fp`. The tables omit
the `fp::` prefix.

| Name                    | Definition                                                     | Meaning                                                             |
| ----------------------- | -------------------------------------------------------------- | ------------------------------------------------------------------- |
| `Alloc<A>`              | `std::allocator<A>`                                            | Common allocator selected by the library                            |
| `Array<A, N>`           | `std::array<A, N>`                                             | Fixed number of elements                                            |
| `Matrix<A, Rows, Cols>` | `Array<Array<A, Cols>, Rows>`                                  | Fixed rows and columns, in indexing order                           |
| `Nothing`               | Class with a deleted default constructor                       | Marks an absent type, such as the unspecified branch of `right(42)` |
| `Null`                  | `std::nullptr_t`                                               | Type of the literal `nullptr`                                       |
| `Ptr<A>`                | `const A*`                                                     | Pointer value with read-only access to the immediate pointee        |
| `Shared<A>`             | `std::shared_ptr<A>`                                           | Shared ownership                                                    |
| `String`                | `std::basic_string<char, std::char_traits<char>, Alloc<char>>` | Owned text                                                          |
| `Tuple<Ts...>`          | `std::tuple<Ts...>`                                            | Values of possibly different types                                  |
| `Unique<A>`             | `std::unique_ptr<A>`                                           | Exclusive ownership with the default deleter                        |
| `Unit`                  | `std::monostate`                                               | A single information-free value, written `unit()`                   |
| `Vector<A>`             | `std::vector<A, Alloc<A>>`                                     | Variable number of elements                                         |

`Alloc` fixes the allocator for both `String` and `Vector<A>`. The
current definitions give exactly `std::string` and `std::vector<A>`.
You can pass them directly to ordinary C++ interfaces. `Array` keeps its
elements inline and takes no allocator parameter.

A mango in a `Box` is still a mango. We don't peel it to reach its core.
Likewise, `cast` treats `Shared<A>` and `Unique<A>` as whole values.
For example, `cast<Shared<const char*>>` stays `Shared<const char*>`.

Use `Shared<const A>` or `Unique<const A>` for read-only access to the
pointee. Passing a raw pointer to `Box` never transfers ownership of the
pointee.

FP++ counts the **outer type arguments** exposed by a type. The default
rule for a template of types includes defaulted arguments. Explicit
[specialisations](../fp/internal/meta/applied.h) give `String` arity zero
and both `Vector<A>` and `Array<A, N>` arity one. For a matrix, that one
argument is a complete row. The same rules apply to the equivalent STL
spellings because an alias introduces no new type.

### Exact substitution and normalisation

[`type_arg` and `rebind`](meta-tools.md) let library authors inspect and
replace type arguments exactly. `cast` is a separate decision at the point
where an operation chooses a payload.

```cpp
using fp::internal::meta::rebind;
using fp::internal::meta::applied::type_arg;

using Raw = rebind<Reading<int>, int[3]>;
using Normalised = rebind<Reading<int>, fp::cast<int[3]>>;
static_assert(std::same_as<type_arg<Raw>, int[3]>);
static_assert(std::same_as<Normalised, Reading<fp::Array<int, 3>>>);

using Row = rebind<fp::Array<int, 3>, double>;
static_assert(std::same_as<Row, fp::Array<double, 3>>);
```

The first assertion inspects a type. It makes no claim about constructing
a `Reading` with a native array payload. The last assertion shows why the
array extent survives rebinding.

## Cast reference

[`fp::cast<T>`](../fp/internal/meta/cast.h) is a type alias. The compiler
asks which [`Box`](../fp/internal/storage/box.h) a hypothetical construction
would deduce and reads its `kind`. No allocation or conversion runs during
this check. A specialisation handles `void` directly.

The [constructor constraints](storage.md#constructing-a-fresh-payload)
apply to the input's value category. For an ordinary value type `T`,
`cast<T>` tests an rvalue. If `T` has an explicitly deleted move constructor
and a public copy constructor, `cast<T&>` can succeed while `cast<T>` fails.

The compiler checks overloads without instantiating the selected constructor
body. For example, `Vector<Unique<int>>` declares a copy constructor, so
deduction can succeed for an lvalue even though copying its elements fails.

These tables group the `@cast` annotations in `box.h` by result. Their
[compile-time tests](../test/src/internal/meta/cast.cpp) cover individual
input variations. `T` stands for an ordinary element whose type survives
conversion. Apply the more specific text and pointer rules where relevant.

### Values and absence

| Input to `cast`                               | Result                |
| --------------------------------------------- | --------------------- |
| `cast<>`, `void` or any cv-qualified `void`   | `Nothing`             |
| `Unit`                                        | `Unit`                |
| `decltype(nullptr)`                           | `Null`                |
| `T`, `T&`, `const T&`, `T&&`                  | `T`                   |
| `String`, `String&&`                          | `String`              |
| `Vector<Array<T, N>>`                         | `Vector<Array<T, N>>` |

`void` supplies no value. `unit()` supplies a value you can put in a
context, as `discard` does. `nullptr` supplies a value of yet another type.
A typed null pointer follows the rules for its pointer type.

### Volatile inputs

**Take a non-volatile snapshot first.** Read the volatile value into an
ordinary variable and pass that variable to FP++.

```cpp
volatile int source = 42;
const int snapshot = source;
auto sample = fp::pure<Reading>(snapshot);
source = 0;
assert(fp::extract(sample) == 42);
```

`Box` rejects volatile values and references to them. `cast` uses the same
deduction rules. The [`NonVolatile` constraint](../fp/internal/meta/volatile.h)
follows raw pointers to their pointees and checks the elements of native
arrays, `Array` and `std::initializer_list`. It treats tuples and smart
pointers as whole values. For example, `Shared<volatile int>` passes this
check and `volatile Shared<int>` fails it.

### Functions and callable objects

For a function `Fn`, passing its name and passing its address give the
same stored type. The pointer preserves the signature, including `noexcept`.
Callable objects follow the ordinary class rule. A generic lambda keeps
its closure type, so the caller can still use it with different arguments.
If a lambda captures a `Unique` by move, pass the lambda as an rvalue.

| Input to `cast`                                               | Result                      |
| ------------------------------------------------------------- | --------------------------- |
| `Fn`, `Fn&`, `Fn*` for a function type `Fn`                   | `Fn*`                       |
| `const U&` for a copyable class, including a function object   | `U`                          |
| `Lambda&` for a copyable lambda                               | `Lambda`                     |
| `std::function<R(Args...)>`                                   | `std::function<R(Args...)>` |

```cpp
auto make_unit = fp::pure<Reading>(fp::unit);
static_assert(std::same_as<decltype(make_unit), Reading<fp::Unit (*)() noexcept>>);
assert(fp::extract(make_unit)() == fp::unit());

auto add = [offset = 2](auto x) { return x + offset; };
auto stored = fp::pure<Reading>(add);
static_assert(std::same_as<decltype(stored), Reading<decltype(add)>>);
assert(fp::extract(stored)(40) == 42);
assert(fp::extract(stored)(0.5) == 2.5);
```

### Raw pointer access

| Input to `cast`                | Result                               |
| ------------------------------ | ------------------------------------ |
| `T*`, `const T*`, `T* const&&` | `Ptr<T>`                             |
| `void*`                        | `Ptr<void>`                          |
| `T**`                          | `Ptr<T*>`, equivalent to `T* const*` |
| `T* (*)[N]`                    | `Ptr<T*[N]>`                         |

The pointer rule copies an address and applies `Ptr` **once**. The caller
must keep the pointee alive. Other writable references can change it.
With two levels of indirection, the immediate pointee is itself a pointer.

```cpp
int value = 1;
int* p = &value;
auto address = fp::pure<Reading>(&p);
static_assert(std::same_as<decltype(fp::extract(address)), int* const* const&>);

// fp::extract(address) = nullptr;   // Cannot replace the stored address.
// *fp::extract(address) = nullptr;  // Cannot replace p through the reading.
**fp::extract(address) = 42;
assert(value == 42);
```

For `const int**` the original `const` also prevents the last assignment.
For a single `int*`, `pure<Reading>(p)` stores `Ptr<int>`. The explicit
`Reading<int*>::pure(p)` keeps `int*` and allows changes to the integer.

### Character pointers and buffers

| Input to `cast`                            | Result           |
| ------------------------------------------ | ---------------- |
| `char*`, `const char*`                     | `String`         |
| `char[N]`, `const char[N]`, `const char[]` | `String`         |
| `Array<char, N>`                           | `Array<char, N>` |

[`fp::string`](../fp/kernel/ctor/string.h) copies up to the first null
character or the end of a native `char[N]` buffer. A non-null pointer or
an array of unknown bound requires a terminator. A null character pointer
gives an empty `String`. The literal `nullptr` alone has no character
pointer type, so `fp::string(nullptr)` is ill-formed. Use `toArray` to
keep all `N` characters of a buffer.

```cpp
char buffer[3] = {'a', '\0', 'b'};
assert(fp::string(buffer) == "a");
auto text = fp::pure<Reading>(buffer);
auto bytes = fp::pure<Reading>(fp::toArray(buffer));
assert(fp::extract(text) == "a");
assert(fp::extract(bytes)[2] == 'b');
```

`Box<String>` calls `fp::string` directly. `toArray` and `toVector` call it
for individual C string elements. Other factories such as `right` can
invoke the ordinary C++ string constructor before storage. Pass them a
valid, terminated C string or call `fp::string(buffer)` first.

### Arrays and matrices

[`toArray`](../fp/kernel/ops/arrays.h) preserves fixed dimensions. It
converts elements recursively when it encounters a nested array or
initializer list. A built-in character buffer counts as one string when
it is an element. `M`, `N`, `K` and `L` are extents.

| Input to `cast`                                                    | Result                                     |
| ------------------------------------------------------------------ | ------------------------------------------ |
| `T[N]`, `const T[N]`                                               | `Array<T, N>`                              |
| `String[N]`, `char*[N]`, `const char*[N]`, `Array<const char*, N>` | `Array<String, N>`                         |
| `char[M][N]`                                                       | `Array<String, M>`                         |
| `Array<Shared<T>, N>`                                              | `Array<Shared<T>, N>`                      |
| `Array<Unique<T>, N>&&`                                            | `Array<Unique<T>, N>`                      |
| `Tuple<Ts...>[N]`, `Array<Tuple<Ts...>, N>`                        | `Array<Tuple<Ts...>, N>`                   |
| `T[M][N]`, `const T[M][N]`                                         | `Matrix<T, M, N>`                          |
| `Array<Array<T, N>, M>`, `Array<Array<const T, N>, M>`             | `Matrix<T, M, N>`                          |
| `Array<Array<char, N>, M>`                                         | `Matrix<char, M, N>`                       |
| `Array<T, N>[M]`, `Array<T[N], M>`                                 | `Matrix<T, M, N>`                          |
| `char*[M][N]`, `const char*[M][N]`, `char[M][N][K]`                | `Matrix<String, M, N>`                     |
| `Unique<T>[M][N]`                                                  | `Matrix<Unique<T>, M, N>`                  |
| `T[M][N][K]`, `Array<Array<Array<T, K>, N>, M>`                    | `Array<Matrix<T, N, K>, M>`                |
| `T[M][N][K][L]`                                                    | `Array<Array<Matrix<T, K, L>, N>, M>`      |
| `Unique<T>[M][N][K][L]`                                            | `Array<Array<Matrix<Unique<T>, K, L>, N>, M>` |

A native array can pass directly to `pure`. For a factory like `right`,
the input also has to be implicitly convertible to the chosen branch type.
Call `toArray` first in that case.

```cpp
int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
auto captured = fp::pure<Reading>(grid);
auto result = fp::right<fp::String>(fp::toArray(grid));
using Grid = fp::Matrix<int, 2, 3>;
static_assert(std::same_as<decltype(captured), Reading<Grid>>);
static_assert(std::same_as<decltype(result), fp::Either<fp::String, Grid>>);
grid[1][2] = 0;
assert(fp::extract(captured)[1][2] == 6);
```

### Initializer lists and vectors

[`toVector`](../fp/kernel/ops/arrays.h) copies the elements of an
initializer list into owned storage. Every list supplies one dynamic
dimension. Each array still supplies a fixed one.

| Input to `cast`                                   | Result                       |
| ------------------------------------------------- | ---------------------------- |
| `std::initializer_list<T>`                        | `Vector<T>`                  |
| `std::initializer_list<const char*>`              | `Vector<String>`             |
| `std::initializer_list<Tuple<Ts...>>`             | `Vector<Tuple<Ts...>>`       |
| `std::initializer_list<Array<T, N>>`              | `Vector<Array<T, N>>`        |
| `std::initializer_list<std::initializer_list<T>>` | `Vector<Vector<T>>`          |

```cpp
using Numbers = std::initializer_list<int>;
auto rows = fp::toVector<Numbers>({{1, 2}, {}, {3}});
assert(rows[1].empty());
assert(rows[2][0] == 3);

auto words = fp::toVector({"first", "second"});
static_assert(std::same_as<decltype(words), fp::Vector<fp::String>>);
auto numbers = fp::pure<Reading>(Numbers{1, 2, 3});
assert(fp::extract(numbers).size() == 3);
```

`pure<F>` needs a typed argument, so supply `Numbers{1, 2, 3}` instead of
bare braces. Use `Vector<Array<T, N>>` for variable height and fixed width,
`Array<Vector<T>, M>` for fixed height and variable width, or
`Vector<Vector<T>>` for variable lengths in both dimensions.

### Where conversion stops

Existing vectors and tuples keep their element types. `cast` treats a
tuple as a single value, even when it contains another tuple.
`Tuple<int, const char*>` owns the pointer value. Use `Tuple<int, String>`
to own the characters.

```cpp
using Entry = fp::Tuple<int, const char*>;
static_assert(std::same_as<fp::cast<const char*>, fp::String>);
static_assert(std::same_as<fp::cast<Entry>, Entry>);
```

`cast<Unique<A>&&>` gives `Unique<A>`. The
[lvalue form](../test/failure/internal/meta/cast/unique_lvalue.cpp)
`cast<Unique<A>&>` fails because a named unique pointer cannot be copied.
Pass `std::move(p)` to transfer ownership into
[storage](storage.md#constructing-a-fresh-payload).

[README](../README.md) · [Operations](operations.md) ·
[Storage](storage.md) · [Meta tools](meta-tools.md)
