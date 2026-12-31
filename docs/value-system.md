<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Value system

**C++ without pointers, refs and nulls**

> **Draft**

| Question | Answer |
| --- | --- |
| What does a C++ type become? | [`fp::cast<T>`](#cast-reference) computes the type. |
| How do I get that value? | [`fp::pack(x)`](#packing-a-value) constructs it. |
| How do I request a specific representation? | Use a [named constructor](#constructors). |
| Who owns the result? | [`pack` returns a value](#copying-and-moving). A [context](#ownership-and-extract) owns its value. |

## Packing a value

```text
pack :: CanPack T => T -> cast<T>
```

[`pack`](../fp/internal/pack.h) follows the structure of the input. The tuple below contains
a reference and a vector of C strings. The result owns the integer
and each string.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <initializer_list>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

int main() {
    int id = 7;
    char label[] = "warm";
    fp::Tuple<int&, fp::Vector<const char*>> input{id, {label, "dry"}};

    auto packed = fp::pack(input);
    using Entry = fp::Tuple<int, fp::Vector<fp::String>>;
    static_assert(std::is_same_v<fp::cast<decltype(input)&>, Entry>);
    static_assert(std::is_same_v<decltype(packed), Entry>);

    id = 8;
    label[0] = 'W';
    assert(std::get<0>(packed) == 7);
    assert(std::get<1>(packed)[0] == "warm");
}
```

Insert the following examples in `main`, up to
[Choosing a value type](#choosing-a-value-type).

## Constructors

```text
string :: IsCStr T => T -> String
```

[`fp::string`](../fp/kernel/ctor/string.h) delegates to `pack` for C strings.
It lives in `fp::kernel::ctor`. The [collection helpers](operations.md#arrays-and-lists)
in `fp::kernel::ops` let you request an array or a vector explicitly.

```cpp
char buffer[3] = {'a', '\0', 'b'};
auto text = fp::string(buffer);
auto bytes = fp::toArray(buffer);
static_assert(std::is_same_v<decltype(text), fp::String>);
static_assert(std::is_same_v<decltype(bytes), fp::Array<char, 3>>);
assert(text == "a");
assert(bytes[2] == 'b');
```

See [character pointers and buffers](#character-pointers-and-buffers)
and the [constructor tests](../test/src/kernel/ctor/string.cpp).

## Types and STL interoperability

The [aliases](../fp/data/types.h) have the same types as their STL
counterparts. Pass them directly to C++ APIs.

| FP++ | C++ |
| --- | --- |
| `Alloc<A>` | `std::allocator<A>` |
| `Array<A, N>` | `std::array<A, N>` |
| `Matrix<A, R, C>` | `Array<Array<A, C>, R>` |
| `Pair<A, B>` | `std::pair<A, B>` |
| `String` | `std::basic_string<char, std::char_traits<char>, Alloc<char>>` |
| `Tuple<Ts...>` | `std::tuple<Ts...>` |
| `Unit` | `std::monostate` |
| `Vector<A>` | `std::vector<A, Alloc<A>>` |

`Alloc` fixes the allocator for `String` and `Vector<A>`. These are
currently `std::string` and `std::vector<A>`. `Array` stores elements inline.

Aliases retain ordinary C++ deduction. For example, `fp::Tuple{7, "warm"}`
deduces `Tuple<int, const char*>`. Packing it gives `Tuple<int, String>`.
See [applied types](meta-tools.md#applied-types) for arity and
[rebind](meta-tools.md#rebind) for exact type substitution.

## Cast reference

[Values](#values-and-absence) · [Volatile](#volatile-inputs) ·
[Callables](#functions-and-callable-objects) · [Pointers](#data-pointers) ·
[Text](#character-pointers-and-buffers) · [Arrays](#arrays-and-matrices) ·
[Vectors](#initializer-lists-and-vectors) · [Tuples and pairs](#tuples-pairs-and-nested-collections)

The rules in [cast.h](../fp/internal/meta/cast.h) define the result type.
Each `pack` overload uses `fp::cast<T>` as its return type. The mapping
for `void` gives `Nothing` and requires no value.

For a move-only class `T`, both `cast<T&>` and `cast<T&&>` give `T`.
The value category matters when constructing the result. `pack(x)`
would need to copy an existing `T`, while `pack(std::move(x))` can move
it. The same rule applies to fields inside a pair or tuple. See the
[worked example](meta-tools.md#accepting-an-input).

The tables omit `fp::` and use `T` for an element that keeps its type.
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
auto sample = fp::pack(snapshot);
source = 0;
assert(sample == 42);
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
auto make_unit = fp::pack(fp::unit);
static_assert(std::is_same_v<decltype(make_unit), fp::Unit (*)() noexcept>);
assert(make_unit() == fp::unit());

auto add = [offset = 2](auto x) { return x + offset; };
auto stored = fp::pack(add);
static_assert(std::is_same_v<decltype(stored), decltype(add)>);
assert(stored(40) == 42);
assert(stored(0.5) == 2.5);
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

`pack` and `fp::string` copy up to the first null character or the end of
a bounded buffer. A non-null pointer or an array of unknown bound needs
a terminator. A null `const char*` produces an empty string. Use
[`toArray`](operations.md#arrays-and-lists) to keep every character.

For a `std::string_view`, `pack` copies exactly `size()` characters, including
embedded nulls. Here we reuse the [three-character buffer](#constructors).

```cpp
auto whole = fp::pack(std::string_view{buffer, 3});
assert(whole.size() == 3 && whole[2] == 'b');
```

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

```cpp
int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
auto captured = fp::pack(grid);
static_assert(std::is_same_v<decltype(captured), fp::Matrix<int, 2, 3>>);
grid[1][2] = 0;
assert(captured[1][2] == 6);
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
auto numbers = fp::pack(Numbers{1, 2, 3});
assert(numbers.size() == 3);
```

`pack` needs a typed argument, so supply `Numbers{1, 2, 3}` instead of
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
can still require moving each element.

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

References or addresses inside your own types keep their original
lifetime requirements. Lambda captures follow the same rule.

## Choosing a value type

Use [`pure<F>(x)`](operations.md#construction-and-access) to put a value
in a context. Pass `x` directly. FP++ handles packing.

`pure<Reading>(42)` returns `Reading<int>`. For `Reading<double>`, pass
`42.0` or convert the input first. [`pure<Reading<double>>(42)`](../test/failure/kernel/ops/pure/applied_type.cpp)
fails because `pure` expects a type constructor.

[Default storage](dev/storage.md) and both branches of `Either` require
[FP++ value types](meta-tools.md#cast). A `const int` input gives
a stored `int`. Access through `extract` is read-only.
`Reading<const int>`, `Reading<int*>` and `Reading<std::string_view>` fail
the value type check.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <string_view>
#include <type_traits>

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>> {
    static auto extract(const Reading& fa) -> const A& { return fa.get(); }
};

int main() {
    std::string_view name = "north";
    auto station = fp::pure<Reading>(name);
    static_assert(std::is_same_v<decltype(station), Reading<fp::String>>);

    const int n = 42;
    static_assert(std::is_same_v<decltype(fp::pack(n)), int>);
    static_assert(std::is_same_v<decltype(fp::pure<Reading>(n)), Reading<int>>);

    auto number = fp::pure<Reading>(static_cast<double>(n));
    static_assert(std::is_same_v<decltype(number), Reading<double>>);
    assert(fp::extract(number) == 42.0);

    // Insert the ownership example here.
}
```

## Ownership and extract

- A fresh `Reading` owns its value. Copying a reading copies a
  fundamental value such as `int` and shares a value such as `String`.
- [`extract`](../fp/kernel/ops/extract.h) returns `const A&`. Keep the owner
  alive and unchanged while using the reference.
- Use `auto` to copy a value that must outlive the owner.

```cpp
const auto& view = fp::extract(station);
static_assert(std::is_same_v<decltype(view), const fp::String&>);
assert(view == "north");

auto saved = fp::extract(fp::pure<Reading>("south"));
static_assert(std::is_same_v<decltype(saved), fp::String>);
assert(saved == "south");
```

`const auto& saved` would dangle at the end of the statement.
`extract` does not extend the temporary reading's lifetime.

Moving a vector into a reading can preserve existing references to
its elements. Avoid writing through them if you need a stable value.

[Storage implementation](dev/storage.md) · [Operations](operations.md) ·
[Meta tools](meta-tools.md) · [Documentation](../README.md#documentation)
