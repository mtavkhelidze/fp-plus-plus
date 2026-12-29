<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Storage and ownership

> **Draft**

Copying a `Reading<int>` copies one integer. Copying a `Reading<User>`
shares one stored user, including the vector of roles. Application code
can use both types in the same way.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <type_traits>
#include <utility>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>>,
                 fp::kernel::mixins::WithFunctor<Reading<A>> {};

struct User {
    fp::String name;
    fp::Vector<fp::String> roles;
};

int main() {
    auto count = fp::pure<Reading>(42);
    auto other = count;
    assert(fp::extract(count) == fp::extract(other));
    assert(&fp::extract(count) != &fp::extract(other));

    auto user = fp::pure<Reading>(User{"Misha", {"author"}});
    auto copy = user;
    assert(fp::extract(copy).name == "Misha");
    assert(&fp::extract(copy) == &fp::extract(user));
}
```

`User` follows the **Rule of Zero**. Its fields manage their own resources,
so the compiler supplies the copy and move operations and the destructor.
A plain `User` still has ordinary C++ value semantics. Sharing starts when
you copy the reading.

The remaining examples fit inside `main` above.

## How Backend selects storage

The free [`pure<F>(x)`](../fp/kernel/ops/pure.h) infers the payload
`A` with [`cast<T>`](type-system.md#cast-reference). An explicit call
to `F<A>::pure(x)` supplies `A` directly. In both cases
[`WithPure`](../fp/kernel/mixins/with_pure.h) lifts the value into `F<A>`.

Dotted arrows show compile-time decisions. Solid arrows follow the value.

```mermaid
flowchart TD
    value(("Value x of type T")) --> free["pure&lt;F&gt;(x)"]
    free -.-> inferred["A = cast&lt;T&gt;"] -.-> backend{"Backend · Is A fundamental?"}
    value --> explicit["F&lt;A&gt;::pure(x)"]
    explicit -.-> backend
    free --> mixin["WithPure"]
    explicit --> mixin
    mixin --> convert["Forward or pack the input"]
    convert --> put["Call the selected backend's put"]
    backend -. Yes .-> inline["StorageStack"]
    backend -. No .-> boxed["StorageBox"]
    put --> inline --> member[("Inline A")]
    put --> boxed --> shared[("Shared const A")]
```

[`Backend<A>`](../fp/internal/storage/backend.h) selects one class using
`std::is_fundamental_v<A>`. `WithPure` holds a single private member of
that type. Only the selected `put` runs. The call needs no virtual dispatch.

| Payload `A` | Backend | Stored member | Copy behaviour |
| --- | --- | --- | --- |
| Fundamental, such as `int`, `double` or `bool` | [`StorageStack`](../fp/internal/storage/stack_storage.h) | `A` | Copies the value |
| Non-fundamental, such as `String`, `Array<int, 3>`, `Unit` or `User` | [`StorageBox`](../fp/internal/storage/box_storage.h) | `std::shared_ptr<const A>` | Shares the stored value |

`StorageStack` keeps `A` inline even if the enclosing container lives on
the heap. `StorageBox` constructs a fresh payload with
`std::make_shared<const A>`. A vector or string may allocate its own buffer
in addition to the storage for the object.

Both classes provide the same two operations. `put` constructs storage
for one payload. `get` returns a const reference to that payload.
Only `WithPure` needs to know the enclosing type `F<A>`.

Neither backend has an empty state. An empty string and a zero-length
array are both valid values. Moving an inline fundamental value copies
it. `StorageBox` copies its handle even from an rvalue so the source
stays populated.

[`Either<L, R>`](../fp/data/either.h) stores one active `EitherValue<T>`
in a variant. Each branch uses `WithPure<EitherValue<T>>`, so copying an
`Either` follows the storage policy of the active branch. Use
[`fold`](user-manual.md#either) to inspect it.

## Constructing a fresh payload

When the representation changes, packing builds the required value.
It follows the structure of arrays, vectors, pairs and tuples. A C string
becomes owned text. Raw and smart data pointers cannot serve as payloads
or as elements of those structures. See the
[type system](type-system.md) for the full rules.

```cpp
char label[] = "north";
auto entry = fp::pure<Reading>(fp::Tuple{42, label});
using Entry = fp::Tuple<int, fp::String>;
static_assert(std::is_same_v<decltype(entry), Reading<Entry>>);
label[0] = 'N';
assert((fp::extract(entry) == Entry{42, "north"}));
```

`WithPure` checks that the [forwarded argument](meta-tools.md#forwarding)
converts implicitly to the requested payload. It calls `pack` when the
representation changes. Otherwise it preserves the argument's value category.
[Volatile inputs](type-system.md#volatile-inputs) require a snapshot
first. Storage constructs the payload directly, so an implicit constructor
can build even an immovable type in place.

```cpp
struct Sample {
    int value;

    Sample(int x) : value(x) {}
    Sample(const Sample&) = delete;
    Sample(Sample&&) = delete;
};

auto sample = Reading<Sample>::pure(42);
auto same = sample;
assert(fp::extract(same).value == 42);
assert(&fp::extract(sample) == &fp::extract(same));
```

## Collection costs

An existing `Vector<int>` already has the required representation.
Passing a named vector to `pure` copies its elements. Passing a mutable
rvalue transfers the vector's buffer. Copying the resulting reading
shares the entire vector. An `Array` stores elements inline, so moving
an array can still require moving each element.

```cpp
fp::Vector<int> xs{1, 2, 3};
auto snapshot = fp::pure<Reading>(xs);
xs[0] = 42;
assert(fp::extract(snapshot)[0] == 1);

auto transferred = fp::pure<Reading>(std::move(xs));
auto shared = transferred;
assert(&fp::extract(shared) == &fp::extract(transferred));
assert(fp::extract(shared)[0] == 42);
```

Mapping and copying have different costs. The
[generic functor](../fp/core/functor.h) stores the arrow result in a
fresh reading. Even `map(identity)` on this reading copies the vector's
elements. FP++ uses the [STL collection aliases](type-system.md#types-and-stl-interoperability),
so an independently stored vector needs its own buffer for its elements.

```cpp
auto mapped = transferred.map(fp::identity);
assert(fp::extract(mapped) == fp::extract(transferred));
assert(&fp::extract(mapped) != &fp::extract(transferred));
```

## Ownership and extract

The selected backend owns the stored `A`. Calling [`extract`](../fp/kernel/ops/extract.h)
returns `const A&` and leaves ownership unchanged. Keep a named owner in
scope and avoid reassigning it while using the reference. If the result
needs to survive independently, copy the value when it is copyable.

```cpp
auto owner = fp::pure<Reading>("north");
const auto& view = fp::extract(owner);
static_assert(std::is_same_v<decltype(view), const fp::String&>);
assert(view == "north");

auto saved = fp::extract(fp::pure<Reading>("south"));
static_assert(std::is_same_v<decltype(saved), fp::String>);
assert(saved == "south");
```

Changing `auto saved` to `const auto& saved` would leave a dangling
reference at the end of the statement. Binding to the reference returned
by `extract` does not extend the temporary reading's lifetime.

Const access protects the stored object through this interface. User-defined
classes and lambda captures can still refer to external state. Moving a
vector into a reading can also preserve pre-existing references to its
elements. Avoid writing through such aliases if the computation needs a
stable value.

## Tests and further reading

- [Packing tests](../test/src/internal/pack.cpp) show recursive conversion
  and the treatment of unchanged collections.
- [Free factory tests](../test/src/kernel/ops/pure.cpp) cover inferred and
  explicit payloads, including in-place construction.
- [Backend tests](../test/src/internal/storage/backend.cpp) check the
  selected class for fundamental and non-fundamental payloads.
- [Inline storage tests](../test/src/internal/storage/stack_storage.cpp) and
  [boxed storage tests](../test/src/internal/storage/box_storage.cpp) exercise
  the storage classes directly.

[README](../README.md) · [Architecture](architecture.md) ·
[Type system](type-system.md) · [Testing](testing.md)
