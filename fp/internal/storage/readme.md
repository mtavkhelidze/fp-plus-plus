<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

### Storage

Internal storage layer for FP++. Not part of the public API.

#### Overview

Two backends, selected automatically based on the value type of the container:

- **`StorageStack`** — for fundamental types (`int`, `double`, etc.).
  Stack-allocated, zero overhead.
- **`StorageBox`** — for everything else. Heap-allocated via `Box`, managed by
  `shared_ptr<const T>`.

Selection is done at compile time in `WithPure` — the user never sees it.

#### Design

- **Copying** — `StorageStack` copies fundamentals by value. `StorageBox` copies
  a `Box<T>` by sharing its `shared_ptr<const T>`. Both storage backends delete
  their move operations.
- **Box rvalues** — constructing or assigning a `Box<T>` from `std::move(box)`
  uses the copy operations. The source stays unchanged and both boxes share the
  same storage.
- **Empty boxes** — `Box()` deduces `Box<Nothing>`. `Box<void>` derives from
  `Box<Nothing>` and inherits its `kind`. Both are empty by default. A
  default-constructed `Box<int>` is empty and keeps `kind = int`.
- **Unchecked access** — Check `empty()` before calling `get()` when a box may
  be empty.
- **Volatile inputs** — `Box`, `cast`, `pure`, `left` and `right` reject
  volatile values and pointers to volatile data at compile time. Read the value
  into a non-volatile local variable first.
- **Smart pointers** — A null smart pointer is a stored value. Copying a
  `Box<std::unique_ptr<T>>` shares the box's storage and keeps a single
  `unique_ptr` in that storage.
- **No empty state in storage** — `StorageBox` has no default constructor.
  Callers of `put` must supply a value that normalises to a nonempty box.
  `Unit`, an empty string and an empty vector are all valid values.
- **`put` is the only construction path** — value constructors are `private`.
  Derived types construct via `put`, which normalises the type and returns the
  correctly-rebound container.
- **Immutable** — `get()` returns `const A&`. The stored value cannot be
  modified after construction.
