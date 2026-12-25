<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

### Storage

Internal storage layer for FP++. Not part of the public API.

#### Overview

Two backends, selected automatically based on the value type of the container:

- **`StorageStack`** — for fundamental types.
  Stack-allocated, zero overhead.
- **`StorageBox`** — for everything else. Heap-allocated via `Box`, managed by
  `shared_ptr<const T>`.

Selection is done at compile time in `WithPure` — the user never sees it.

#### Design

- **Normalisation** — The deduction guides in [box.h](box.h) select the
  stored type. An explicit template argument bypasses deduction.
- **Reboxing** — C++20 copy deduction preserves the type of an existing
  box. For `Box<T> b`, `Box(Box(b))` is still a `Box<T>` and shares its
  storage. An empty box stays empty.
- **Arrays and lists** — Each guide deduces one element type at a time.
  Unchanged arrays go directly into storage. The constructors use
  [`toArray` and `toVector`](../../kernel/ops/arrays.h) for conversions.
- **Tuple inputs** — An empty box in a tuple or its nested tuples makes the
  whole result empty. `Box` checks this before moving any elements. Populated
  boxes contribute their stored values.
- **Copying** — `StorageStack` copies fundamentals by value. `StorageBox` copies
  a `Box<T>` by sharing its `shared_ptr<const T>`. Both storage backends delete
  their move operations.
- **Box rvalues** — constructing or assigning a `Box<T>` from `std::move(box)`
  uses the copy operations. The source stays unchanged and both boxes share the
  same storage.
- **Empty boxes** — `Box()` deduces an empty `Box<Nothing>`. A default-constructed
  `Box<T>` is empty. `Box(unit())` stores a `Unit` value.
- **Null literal** — `Box(nullptr)` deduces `Box<Null>` and stores `nullptr`.
  Its `empty()` returns `false`. A default-constructed `Box<Null>` is empty.
- **Raw pointers** — Deduction applies `Ptr<T>` once. For `T**`, the
  stored type is `Ptr<T*>`. Both `get()` and `*get()` are read-only,
  while `**get()` can modify a mutable pointee. An explicit `Box<T*>` skips
  deduction and returns `T* const&`. Character pointers deduce `String`.
- **Unchecked access** — Check `empty()` before calling `get()` when a box may
  be empty.
- **Volatile inputs** — Read the value into a non-volatile local variable first.
- **Smart pointers** — A null smart pointer is a stored value. Copying a
  `Box<std::unique_ptr<T>>` shares the box's storage and keeps a single
  `unique_ptr` in that storage.
- **No empty state in storage** — `StorageBox` has no default constructor.
  Callers of `put` must supply a value that normalises to a nonempty box.
  `Unit`, an empty string and an empty vector are all valid values.
- **`put` is the only construction path** — value constructors are `private`.
  For `F<A>`, `type_arg<F<A>>` selects exactly `A`. The stack backend stores
  `A` directly and the box backend uses `Box<A>`.
  The free factory `pure<F>(x)` chooses `F<cast<T>>` for input type `T`.
  An explicit `F<T*>::pure(p)` keeps the declared pointer type.
- **Immutable** — `StorageBox::get()` preserves the read-only reference
  returned by the box.
