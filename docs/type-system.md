<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Type system

> **Draft**

[`fp::cast<T>`](../fp/internal/meta/cast.h) determines the FP++ type
of an input at compile time. [`fp::pack(x)`](../fp/internal/pack.h)
produces an ordinary value of that type. Use
[`pure<F>(x)`](operations.md#construction-and-access) to lift the value
into a context.

Packing follows the structure of the input. In this example the tuple
contains an integer reference and a vector of C strings. The packed
result owns the integer and each string.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <initializer_list>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>>,
                 fp::kernel::mixins::WithFunctor<Reading<A>> {};

int main() {
    int id = 7;
    char label[] = "warm";
    fp::Tuple<int&, fp::Vector<const char*>> input{id, {label, "dry"}};

    auto packed = fp::pack(input);
    auto reading = fp::pure<Reading>(input);
    using Entry = fp::Tuple<int, fp::Vector<fp::String>>;
    static_assert(std::is_same_v<fp::cast<decltype(input)&>, Entry>);
    static_assert(std::is_same_v<decltype(packed), Entry>);
    static_assert(std::is_same_v<decltype(reading), Reading<Entry>>);

    id = 8;
    label[0] = 'W';
    assert(std::get<0>(packed) == 7);
    assert(std::get<1>(packed)[0] == "warm");
    assert(fp::extract(reading) == packed);
}
```

The remaining examples fit inside `main` above.

## Choosing a payload

1. [`pure<F>`](../fp/kernel/ops/pure.h) deduces the input type `T`
   and selects `F<fp::cast<T>>`.
2. It forwards the original argument to `F<A>::pure`. For a
   `Reading<A>`, [`WithPure`](../fp/kernel/mixins/with_pure.h) lifts the
   value using the [backend for `A`](storage.md#how-backend-selects-storage).
   An explicit call to `Reading<A>::pure(x)` fixes the target type `A`.
3. [`extract`](../fp/kernel/ops/extract.h) returns `const A&` for this
   instance. The lifetime of the reference depends on the stored value.

An explicit payload must already satisfy [`IsFPValue`](meta-tools.md#cast).
`WithPure` checks this when the compiler instantiates the mixin. For example,
`Reading<int*>` and `Reading<std::string_view>` fail that check. An explicit
target can still accept an implicit conversion.

```cpp
auto number = Reading<double>::pure(42);
static_assert(std::is_same_v<decltype(number), Reading<double>>);

std::string_view name = "north";
auto station = fp::pure<Reading>(name);
static_assert(std::is_same_v<decltype(station), Reading<fp::String>>);
```

[`fmap`](../fp/kernel/ops/fmap.h) also connects type deduction to storage.
It checks the arrow and the functor before dispatching. The
[generic functor](../fp/core/functor.h) obtains the exact result type `B`
of the arrow and calls `F<cast<B>>::pure` with the result. An arrow can
return a C string while its caller receives an owned `String`.

```cpp
auto classify = [](int c) { return c <= 0 ? "freezing" : "above freezing"; };
auto status = fp::fmap(classify)(fp::pure<Reading>(-3));
static_assert(std::is_same_v<decltype(status), Reading<fp::String>>);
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
| `Pair<A, B>`            | `std::pair<A, B>`                                              | Two values with named `first` and `second` members                  |
| `String`                | `std::basic_string<char, std::char_traits<char>, Alloc<char>>` | Owned text                                                          |
| `Tuple<Ts...>`          | `std::tuple<Ts...>`                                            | Values of possibly different types                                  |
| `Unit`                  | `std::monostate`                                               | A single information-free value, written `unit()`                   |
| `Vector<A>`             | `std::vector<A, Alloc<A>>`                                     | Variable number of elements                                         |

`Alloc` fixes the allocator for both `String` and `Vector<A>`. The
current definitions give exactly `std::string` and `std::vector<A>`.
You can pass them directly to ordinary C++ interfaces. `Array` keeps its
elements inline and takes no allocator parameter.

The aliases use ordinary C++ construction and type deduction. For example,
`Tuple<int, const char*>` and `Tuple<int, String>` are different types.
Packing the former produces the latter. The conversion applies equally
to `std::tuple` and the FP++ alias.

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
static_assert(std::is_same_v<type_arg<Raw>, int[3]>);
static_assert(std::is_same_v<Normalised, Reading<fp::Array<int, 3>>>);

using Row = rebind<fp::Array<int, 3>, double>;
static_assert(std::is_same_v<Row, fp::Array<double, 3>>);
```

The first assertion inspects a type. It makes no claim about constructing
a `Reading` with a native array payload. The last assertion shows why the
array extent survives rebinding.

## Cast reference

The rules in [cast.h](../fp/internal/meta/cast.h) define the result type.
Each `pack` overload uses `fp::cast<T>` as its return type. The mapping
for `void` gives `Nothing` and requires no value.

For a move-only class `T`, both `cast<T&>` and `cast<T&&>` give `T`.
The value category matters when constructing the result. `pack(x)`
would need to copy an existing `T`, while `pack(std::move(x))` can move
it. The same rule applies to fields inside a pair or tuple. See the
[worked example](meta-tools.md#accepting-an-input).

The tables below use `T` for an ordinary element that keeps its type.
See the [type tests](../test/src/internal/meta/cast.cpp) and
[value tests](../test/src/internal/pack.cpp) for concrete examples.

### Values and absence

| Input to `cast`                               | Result                |
| --------------------------------------------- | --------------------- |
| `cast<>`, `void` or any cv-qualified `void`   | `Nothing`             |
| `Unit`                                        | `Unit`                |
| `T`, `T&`, `const T&`, `T&&`                  | `T`                   |
| `String`, `String&&`                          | `String`              |
| `Vector<Array<T, N>>`                         | `Vector<Array<T, N>>` |

`void` supplies no value. `unit()` supplies a value you can put in a
context, as `discard` does.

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

`pack` checks the original input before it can lose qualifiers.
The [`NonVolatile` constraint](../fp/internal/meta/volatile.h) checks
raw pointers and their pointees. It also follows elements inside native
arrays, `Array`, `Vector`, `Tuple`, `Pair` and `std::initializer_list`. See
the [rejected inputs](../test/failure/internal/pack).

### Functions and callable objects

For a function `Fn`, passing its name and passing its address give the
same stored type. The pointer preserves the signature, including `noexcept`.
Callable objects follow the ordinary class rule. A generic lambda keeps
its closure type, so the caller can still use it with different arguments.
Pass a move-only closure as an rvalue.

| Input to `cast`                                               | Result                      |
| ------------------------------------------------------------- | --------------------------- |
| `Fn`, `Fn&`, `Fn*` for a function type `Fn`                   | `Fn*`                       |
| `const U&` for an ordinary class, including a function object  | `U`                          |
| `Lambda&` for a lambda                                        | `Lambda`                     |
| `std::function<R(Args...)>`                                   | `std::function<R(Args...)>` |

```cpp
auto make_unit = fp::pure<Reading>(fp::unit);
static_assert(std::is_same_v<decltype(make_unit), Reading<fp::Unit (*)() noexcept>>);
assert(fp::extract(make_unit)() == fp::unit());

auto add = [offset = 2](auto x) { return x + offset; };
auto stored = fp::pure<Reading>(add);
static_assert(std::is_same_v<decltype(stored), Reading<decltype(add)>>);
assert(fp::extract(stored)(40) == 42);
assert(fp::extract(stored)(0.5) == 2.5);
```

### Data pointers

`pack` rejects `nullptr` and raw data pointers such as `int*` and `void*`.
It also rejects `std::unique_ptr`, `std::shared_ptr` and `std::weak_ptr`.
These rules apply recursively. For instance, `Vector<Pair<int, int*>>`
fails even if the vector is empty. At a C++ interface, check the pointer
and pass the value you want to keep.

```cpp
int n = 10;
int* p = &n;
auto saved = fp::pack(*p);
n = 20;
assert(saved == 10);
```

A [C string](#character-pointers-and-buffers) supplies
characters to copy, and a [function pointer](#functions-and-callable-objects)
supplies a callable.

### Character pointers and buffers

| Input to `cast`                            | Result           |
| ------------------------------------------ | ---------------- |
| `char*`, `const char*`                     | `String`         |
| `char[N]`, `const char[N]`, `const char[]` | `String`         |
| `std::string_view`                         | `String`         |
| `Array<char, N>`                           | `Array<char, N>` |

[`fp::string`](../fp/kernel/ctor/string.h) copies up to the first null
character or the end of a native `char[N]` buffer. Text supplied through
a pointer or an array of unknown bound requires a terminator. Use
`toArray` to keep all `N` characters of a buffer.

```cpp
char buffer[3] = {'a', '\0', 'b'};
assert(fp::string(buffer) == "a");
auto text = fp::pure<Reading>(buffer);
auto bytes = fp::pure<Reading>(fp::toArray(buffer));
assert(fp::extract(text) == "a");
assert(fp::extract(bytes)[2] == 'b');
```

For a `std::string_view`, `pack` copies exactly `size()` characters, including
embedded nulls. The view only needs to remain valid during the copy.

```cpp
auto whole = fp::pack(std::string_view{buffer, 3});
assert(whole.size() == 3 && whole[2] == 'b');
```

These rules also apply to text inside collections and when constructing
a [branch of `Either`](operations.md#either).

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
| `Tuple<int, const char*>[N]`                                       | `Array<Tuple<int, String>, N>`             |
| `T[M][N]`, `const T[M][N]`                                         | `Matrix<T, M, N>`                          |
| `Array<Array<T, N>, M>`, `Array<Array<const T, N>, M>`             | `Matrix<T, M, N>`                          |
| `Array<Array<char, N>, M>`                                         | `Matrix<char, M, N>`                       |
| `Array<T, N>[M]`, `Array<T[N], M>`                                 | `Matrix<T, M, N>`                          |
| `char*[M][N]`, `const char*[M][N]`, `char[M][N][K]`                | `Matrix<String, M, N>`                     |
| `T[M][N][K]`, `Array<Array<Array<T, K>, N>, M>`                    | `Array<Matrix<T, N, K>, M>`                |
| `T[M][N][K][L]`                                                    | `Array<Array<Matrix<T, K, L>, N>, M>`      |

A native array can pass directly to `pack`, `pure`, `left` or `right`.

```cpp
int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
auto captured = fp::pure<Reading>(grid);
auto result = fp::right<fp::String>(grid);
using Grid = fp::Matrix<int, 2, 3>;
static_assert(std::is_same_v<decltype(captured), Reading<Grid>>);
static_assert(std::is_same_v<decltype(result), fp::Either<fp::String, Grid>>);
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
| `std::initializer_list<Pair<int, const char*>>`   | `Vector<Pair<int, String>>`  |
| `std::initializer_list<Array<T, N>>`              | `Vector<Array<T, N>>`        |
| `std::initializer_list<std::initializer_list<T>>` | `Vector<Vector<T>>`          |

```cpp
using Numbers = std::initializer_list<int>;
auto rows = fp::toVector<Numbers>({{1, 2}, {}, {3}});
assert(rows[1].empty());
assert(rows[2][0] == 3);

auto words = fp::toVector({"first", "second"});
static_assert(std::is_same_v<decltype(words), fp::Vector<fp::String>>);
auto numbers = fp::pure<Reading>(Numbers{1, 2, 3});
assert(fp::extract(numbers).size() == 3);
```

`pure<F>` needs a typed argument, so supply `Numbers{1, 2, 3}` instead of
bare braces. Use `Vector<Array<T, N>>` for variable height and fixed width,
`Array<Vector<T>, M>` for fixed height and variable width, or
`Vector<Vector<T>>` for variable lengths in both dimensions.

### Tuples, pairs and nested collections

Packing a `Tuple` or `Pair` determines each field's type independently.
The same rules apply at every level of a `Vector`, `Array`, native array
or initializer list. A pair stays a pair and a tuple keeps its arity.

```cpp
using Tag = fp::Pair<int, const char*>;
using Tags = fp::Vector<fp::Pair<int, fp::String>>;
auto tags = fp::pack(fp::Vector<Tag>{{1, "first"}, {2, "second"}});
static_assert(std::is_same_v<decltype(tags), Tags>);
assert(tags[1].second == "second");
```

### Copying and moving

FP++ uses standard containers. The compiler can determine whether the
representation changes from the types alone. For example, converting
`Vector<const char*>` to `Vector<String>` requires visiting each element.
A `Vector<String>` already has the right representation.

```cpp
fp::Vector<int> numbersToPack{1, 2, 3};
auto copied = fp::pack(numbersToPack);
auto moved = fp::pack(std::move(numbersToPack));
assert(copied == moved);
```

Packing the lvalue copies its three elements. Moving the vector transfers
its buffer. Fixed-size arrays store elements inline, so moving an array
can still require moving each element. Copying a `Reading<Vector<int>>`
shares the stored vector. See [storage](storage.md) for the difference
between copying a context and constructing a fresh value.

### Where conversion stops

FP++ treats application-defined classes and callable objects as whole
values. Packing leaves their field types and captures alone. For a
record, choose value types for its fields and follow the **Rule of Zero**.
Let the compiler generate copying, moving and destruction from those fields.

```cpp
struct User {
    fp::String name;
    fp::Vector<fp::String> roles;
};

auto user = fp::pack(User{"Misha", {"reader", "author"}});
static_assert(std::is_same_v<decltype(user), User>);
assert(user.roles[1] == "author");
```

A record that stores a reference or an address still has its original
lifetime requirements. The type system cannot infer those requirements
by inspecting arbitrary C++ objects.

[README](../README.md) · [Operations](operations.md) ·
[Storage](storage.md) · [Meta tools](meta-tools.md)
