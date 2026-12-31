<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Storage and ownership

> **Draft**

[Development](README.md) · [Ownership and extract](../value-system.md#ownership-and-extract)

[`fp::internal::storage::EnableStorage<FA>`](../../fp/internal/storage/enable_storage.h)
owns a private `Backend<A>`. A data type can use this facility with its own
constructor and accessors, independently of any typeclass.
The default [`Pointed<F>`](../../fp/core/pointed.h) constructs an aggregate
with `EnableStorage<F<A>>` as its first base. `Reading` adds `extract`
separately so the example can inspect the stored value.

The addresses below show which copies share storage.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <type_traits>
#include <utility>

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>>,
                 fp::kernel::mixins::WithFunctor<Reading<A>> {
    static auto extract(const Reading& fa) -> const A& { return fa.get(); }
};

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

The remaining examples fit inside `main` above.

## How Backend selects storage

The free [`pure<F>(x)`](../../fp/kernel/ops/pure.h) infers the value type
`A` with [`cast<T>`](../value-system.md#cast-reference). The default
`Pointed<F>` forwards or packs the input. `storage::put<F<A>>` constructs
the storage base without exposing its backend.

Dotted arrows show compile-time decisions. Solid arrows follow the value.

```mermaid
flowchart TD
    value(("Value x of type T")) --> free["pure&lt;F&gt;(x)"]
    free -.-> inferred["A = cast&lt;T&gt;"] -.-> backend{"Backend · Is A fundamental?"}
    free --> pointed["Pointed&lt;F&gt;::pure(x)"]
    pointed --> convert["Forward or pack the input"]
    convert --> put["EnableStorage calls Backend&lt;A&gt;::put"]
    backend -. Yes .-> inline["StorageStack"]
    backend -. No .-> boxed["StorageBox"]
    put --> inline --> member[("Inline A")]
    put --> boxed --> shared[("Shared const A")]
```

[`Backend<A>`](../../fp/internal/storage/backend.h) selects one class using
`std::is_fundamental_v<A>`. Only the selected `put` runs. The call
needs no virtual dispatch.

| Value type `A` | Backend | Stored member | Copy behaviour |
| --- | --- | --- | --- |
| Fundamental, such as `int`, `double` or `bool` | [`StorageStack`](../../fp/internal/storage/stack_storage.h) | `A` | Copies the value |
| Non-fundamental, such as `String`, `Array<int, 3>`, `Unit` or `User` | [`StorageBox`](../../fp/internal/storage/box_storage.h) | `std::shared_ptr<const A>` | Shares the stored value |

`StorageStack` keeps `A` inline even if the enclosing container lives on
the heap. `StorageBox` constructs a new value with
`std::make_shared<const A>`. A vector or string may allocate its own buffer
in addition to the storage for the object.

Both classes provide the same two operations. `put` constructs storage
for one value. `get` returns a const reference to it.
`EnableStorage` exposes `get()` to derived types as a protected member.

Neither backend has an empty state. An empty string and a zero-length
array are both valid values. Moving an inline fundamental value copies
it. `StorageBox` copies its handle even from an rvalue so the source
stays populated.

[`Either<L, R>`](../../fp/data/either.h) holds a variant of `Backend<L>`
and `Backend<R>`. Copies follow the active branch's storage policy.
Use [`fold`](../user-manual.md#either) to inspect the value.

## Constructing a value in place

[`pack::forward`](../meta-tools.md#forwarding) preserves the input category
when the value type already matches. The selected backend constructs
the stored value directly. A type can be a valid FP++ value even if an
existing instance cannot be copied or moved into storage.
See the [packing tests](../../test/src/internal/meta/packing.cpp).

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
[generic functor](../../fp/core/functor.h) stores the arrow result in a
fresh reading. Even `map(identity)` on this reading copies the vector's
elements. FP++ uses the [STL collection aliases](../value-system.md#types-and-stl-interoperability),
so an independently stored vector needs its own buffer for its elements.

```cpp
auto mapped = transferred.map(fp::identity);
assert(fp::extract(mapped) == fp::extract(transferred));
assert(&fp::extract(mapped) != &fp::extract(transferred));
```

## Tests and further reading

- [Packing tests](../../test/src/internal/pack.cpp) show recursive conversion
  and the treatment of unchanged collections.
- [Free factory tests](../../test/src/kernel/ops/pure.cpp) cover inference,
  value conversion and ownership.
- [EnableStorage tests](../../test/src/internal/storage/enable_storage.cpp)
  show a type that uses the backend independently of `pure` and `extract`.
- [Backend tests](../../test/src/internal/storage/backend.cpp) check the
  selected backend for fundamental and non-fundamental types.
- [Inline storage tests](../../test/src/internal/storage/stack_storage.cpp) and
  [boxed storage tests](../../test/src/internal/storage/box_storage.cpp) exercise
  the storage classes directly.

[README](../../README.md) · [Architecture](../architecture.md) ·
[Value system](../value-system.md) · [Testing](testing.md)
