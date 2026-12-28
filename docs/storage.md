<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Box and storage strategies

> **Draft**

What does copying a reading cost? For a temperature, two readings each
hold an integer. Map the temperature to a description and copies of the
result share one string. The same free functions work in both cases.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <concepts>
#include <memory>
#include <utility>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>>,
                 fp::kernel::mixins::WithFunctor<Reading<A>> {};

int main() {
    auto temperature = fp::pure<Reading>(-3);
    auto copy = temperature;
    assert(fp::extract(temperature) == fp::extract(copy));
    assert(&fp::extract(temperature) != &fp::extract(copy));

    auto classify = [](int c) { return c <= 0 ? "freezing" : "above freezing"; };
    auto status = fp::fmap(classify)(temperature);
    auto shared = status;
    assert(fp::extract(status) == "freezing");
    assert(&fp::extract(status) == &fp::extract(shared));
}
```

The remaining examples fit inside `main` above. `Box` and the storage
classes are implementation details. Application code normally uses
[`pure` and `extract`](operations.md) through `<fp/fp.h>`.

## How WithPure selects storage

For `pure<Reading>(x)` the free function first chooses the payload type
`A = cast<T>` for input type `T`.
[`WithPure<Reading<A>>`](../fp/kernel/mixins/with_pure.h)
then inherits the selected storage class privately. Its selector tests
`std::is_fundamental_v<A>` at compile time.

**Planned conversion path.** Dotted arrows show type deduction. An explicit
call to `F<A>::pure(x)` already supplies `A`. Today `StorageStack` and `Box`
use [`meta::forward::to<A>`](../fp/internal/meta/forward.h) for ordinary
inputs. `Box` still handles C strings, arrays and initializer lists.
The plan is for `WithPure` to forward or convert the input before `put`.

```mermaid
flowchart TD
    value(("Value x of type T")) --> free["pure&lt;F&gt;(x)"]
    free -.-> inferred["A = cast&lt;T&gt;"]
    inferred -.-> mixin["WithPure&lt;F&lt;A&gt;&gt;"]
    free --> mixin
    value --> explicit["F&lt;A&gt;::pure(x)"] --> mixin
    mixin --> convert["Forward or convert the input for A"]
    convert --> fundamental{"Is A fundamental?"}
    fundamental -->|Yes| inline["StorageStack"] --> member[("Inline A")]
    fundamental -->|No| boxed["StorageBox"] --> box[("Box&lt;A&gt;")]
```

| Payload `A` | Base class | Stored member | Copy behaviour |
| --- | --- | --- | --- |
| Fundamental, such as `int`, `double`, `bool` or `Null` | [`StorageStack<Reading<A>>`](../fp/internal/storage/stack_storage.h) | `A` | Copies the value |
| Non-fundamental, such as `String`, `Array<int, 3>`, `Ptr<int>` or `Unit` | [`StorageBox<Reading<A>>`](../fp/internal/storage/box_storage.h) | `Box<A>` | Shares the stored value |

The criterion is the C++ type category. Even a small raw pointer takes the
boxed path. `Null` is `std::nullptr_t`, a fundamental type. `Unit` is
`std::monostate`, a class type.

`StorageStack` means that the payload lives **inside its container**. A
container allocated on the heap still keeps its fundamental payload inline.
`StorageBox` holds a handle to a separately allocated value.

The mixin uses compile-time inheritance. There is no virtual call, runtime
type lookup or branch to choose a strategy. The cost of a strategy remains
visible. Constructing a fresh boxed payload uses `std::make_shared` and
copying a box involves shared ownership. A payload such as a vector can
also manage memory of its own.

### From a free function to a stored value

1. [`pure<F>(x)`](../fp/kernel/ops/pure.h) checks the chosen `F<A>` and
   forwards `x` to `F<A>::pure`. An explicit call to `F<A>::pure(x)` starts
   with `A` already fixed.
2. `WithPure` calls the selected base's protected `put`. The base's value
   constructors are private. `StorageStack` initialises the inline member.
   `StorageBox` constructs `Box<A>` from the forwarded argument.
3. [`extract(fa)`](../fp/kernel/ops/extract.h) calls `FA::extract(fa)`.
   `WithPure` accesses the selected base's `get()` through a static cast.

In the opening example, [`fmap`](../fp/kernel/ops/fmap.h) dispatches to
the [generic functor](../fp/core/functor.h). It extracts the integer,
invokes `classify`, and stores the resulting text through
`Reading<String>::pure`. The change in payload type selects a different
base for the result. The original integer remains intact.

This strategy belongs to `WithPure`. A [custom functor](typeclass-howto.md)
can implement its own mapping and representation.

[`Either<L, R>`](../fp/data/either.h) stores one active `EitherValue<T>`
in a variant. Index 0 selects Left and index 1 selects Right. The index
distinguishes the branches even when `L` and `R` are the same type.
Each branch uses `WithPure<EitherValue<T>>`, so copying an `Either`
follows the storage policy of the active branch. Use
[`fold`](user-manual.md#either) to inspect it.

## Ownership and extract

`WithPure` owns the stored `A`. Calling `extract` returns `const A&` and
leaves ownership unchanged. Keep a named owner in scope and avoid
reassigning it while using the reference. If the result needs to survive
independently, copy the value when it is copyable.

```cpp
auto owner = fp::pure<Reading>("north");
const auto& view = fp::extract(owner);
static_assert(std::same_as<decltype(view), const fp::String&>);
assert(view == "north");

auto saved = fp::extract(fp::pure<Reading>("south"));
static_assert(std::same_as<decltype(saved), fp::String>);
assert(saved == "south");
```

Changing `auto saved` to `const auto& saved` would leave a dangling
reference at the end of the statement. The temporary reading is the only
owner. Binding to the reference returned by `extract` does not extend its
lifetime. For a pointer payload, copying the address still leaves the
pointee's lifetime in the hands of its owner.

## Box deduction and construction

[`Box<A>`](../fp/internal/storage/box.h) stores a `std::shared_ptr<const A>`
and exposes `A` as `Box<A>::kind`. Two steps use the same deduction rules.

- At compile time, [`cast<T>`](../fp/internal/meta/cast.h) consults the
  deduced `kind` in an unevaluated expression. See the
  [`@cast` reference](type-system.md#cast-reference) for the mappings.
- When constructing a value, `Box(x)` deduces its payload. `Box<A>(x)`
  instead uses the specified `A`. In either case, the selected constructor
  must successfully create the stored value.

The class, deduction guides and converting constructors check
[volatile inputs](type-system.md#volatile-inputs). Even an explicit
`Box<int>` rejects a `volatile short` before it can convert to `int`.

Each populated box holds one value. To store a pair, use
`Box(Tuple{a, b})`. The tuple keeps its element types.
See [where conversion stops](type-system.md#where-conversion-stops).

The following example compares an inferred pointer type with an explicit
one. It brings the internal `Box` name into scope locally.

```cpp
using fp::internal::storage::Box;

int value = 1;
auto inferred = Box(&value);
Box<int*> explicit_pointer(&value);
static_assert(std::same_as<decltype(inferred.get()), const int* const&>);
static_assert(std::same_as<decltype(explicit_pointer.get()), int* const&>);

*explicit_pointer.get() = 2;
assert(*inferred.get() == 2);
```

The box owns a copy of the pointer. Both boxes observe the same integer.
Const access to the stored object is shallow. See
[raw pointer access](type-system.md#raw-pointer-access) for further levels
of indirection.

### Empty and null

`Box::empty()` checks whether the shared handle holds a payload. An empty
string, a zero-length array and a null address can all be present values.

| Expression | Deduced or specified type | State |
| --- | --- | --- |
| `Box()` | `Box<Nothing>` | Empty |
| `Box<String>{}` | `Box<String>` | Empty |
| `Box(unit())` | `Box<Unit>` | Present unit value |
| `Box(nullptr)` | `Box<Null>` | Present null literal |
| `Box(static_cast<int*>(nullptr))` | `Box<Ptr<int>>` | Present null pointer |
| `Box(static_cast<const char*>(nullptr))` | `Box<String>` | Present empty string |
| `Box(Array<int, 0>{})` | `Box<Array<int, 0>>` | Present empty array |

**Check `empty()` before calling `get()` on a possibly empty box.**
`get()` dereferences the shared handle without checking it.

Neither storage base has a default constructor. Callers of `StorageBox::put`
must supply an input that produces a populated box. Passing an existing
empty `Box<String>` can bypass this expectation. The caller must check it
before constructing a container because `extract` assumes a value exists.

### Copies, moves and reboxing

Copying a populated box shares its allocation. Reboxing an existing
`Box<A>` uses C++ copy deduction, so `Box(existing)` is still `Box<A>`.
The internal mappings `cast<Box<A>&>`, `cast<const Box<A>&>` and
`cast<Box<A>&&>` all yield `A`. Reboxing an empty box preserves its type
and its empty state.

```cpp
auto original = Box("north");
auto again = Box(Box(original));
static_assert(std::same_as<decltype(again), Box<fp::String>>);
assert(&again.get() == &original.get());

auto from_rvalue = Box(std::move(original));
assert(!original.empty());
assert(&from_rvalue.get() == &original.get());

Box<fp::String> assigned;
assigned = std::move(original);
assert(&assigned.get() == &original.get());
```

`Box` declares copy construction and copy assignment. The two uses of
`std::move` above select those copy operations. The storage bases explicitly
delete their own move operations. A derived container may still accept an
rvalue through a copy constructor or copy assignment.

### Constructing a fresh payload

For an input of type `T`, [`meta::forward::to<A>`](meta-tools.md#forwarding)
checks the conversion and forwards the argument to storage. Storage can
construct an `A` in place even when `A` has no copy or move constructor.

```cpp
struct Sample {
    int value;

    Sample(int x) : value(x) {}
    Sample(const Sample&) = delete;
    Sample(Sample&&) = delete;
};

auto sample = Reading<Sample>::pure(42);
assert(fp::extract(sample).value == 42);
```

Checking conversion to `const A&` would also accept a named `Unique<int>`
even though storing it would require a copy. Checking only
`std::constructible_from<A, T&&>` would let a raw pointer select the
explicit constructor of `Unique` or `Shared` and take ownership.

```cpp
const short n = 3;
const Box<int> count(n);
assert(count.get() == 3);
static_assert(!std::constructible_from<Box<fp::Vector<int>>, int>);
assert(Box(fp::Vector<int>(3)).get().size() == 3);
assert(Box(fp::Vector<int>{3}).get().size() == 1);
```

For a boxed payload, `Box` forwards the argument to `std::make_shared<const A>`.
If `A` has both `A(long)` and `explicit A(int)`, the first permits an implicit
conversion from `int` and direct initialisation selects the second.

An rvalue can still use a copy constructor if the type declares no move
constructor. If overload resolution selects an explicitly deleted move
constructor, `Box` rejects the rvalue. Pass a copyable lvalue in that case.

| Input | How the value enters storage |
| --- | --- |
| Ordinary `A` | Forwarding preserves the value category. Typically an lvalue copies and an rvalue moves. |
| `Shared<T>` | Copying shares ownership of the pointee. Moving transfers the caller's share. |
| `Unique<T>` | Moving transfers exclusive ownership to the stored pointer. A named pointer requires an explicit move. |
| Fixed array already of the chosen type | An lvalue is copied. A mutable rvalue can move its elements directly into storage. |
| Array requiring conversion | [`toArray`](../fp/kernel/ops/arrays.h) builds an owned array, forwarding elements according to the input's value category. |
| Initializer list | [`toVector`](../fp/kernel/ops/arrays.h) copies the elements before the list expires. |
| C string | [`fp::string`](../fp/kernel/ctor/string.h) copies the characters into an owned `String`, respecting a known array bound. |

For example, a fixed array can transfer ownership of its elements.

```cpp
fp::Array<std::unique_ptr<int>, 1> input{};
input[0] = std::make_unique<int>(42);
auto moved = Box(std::move(input));
assert(input[0] == nullptr);
assert(moved.get()[0] != nullptr);
assert(*moved.get()[0] == 42);
```

When you copy a box holding a `Unique<T>`, both boxes share the same
pointer object. That object remains the sole owner of its pointee.

```cpp
auto unique = std::make_unique<int>(42);
auto boxed = Box(std::move(unique));
auto second = boxed;
assert(unique == nullptr);
assert(&boxed.get() == &second.get());
assert(*second.get() == 42);
```

## Tests and further reading

- [Free factory tests](../test/src/kernel/ops/pure.cpp) compare inferred and
  explicit payloads and check that arrays and lists survive extraction.
- [Box tests](../test/src/internal/storage/box.cpp) check addresses, element
  ownership, buffer bounds, nulls, copy behaviour and reboxing.
- [Inline storage tests](../test/src/internal/storage/stack_storage.cpp) and
  [boxed storage tests](../test/src/internal/storage/box_storage.cpp) exercise
  the storage classes directly.
- [Array conversion tests](../test/src/kernel/ops/arrays.cpp) cover
  mixed arrays, ragged rows and move-only elements.

[README](../README.md) · [Architecture](architecture.md) ·
[Type system](type-system.md) · [Testing](testing.md)
