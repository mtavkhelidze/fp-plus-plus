# Either decisions

## Type and storage

- `Either<L, R>` is a data type in `fp::data`, not a typeclass.
- It stores one active `EitherValue<L>` or `EitherValue<R>` in a
  `std::variant`. Each `EitherValue<T>` uses `WithPure<T>` storage.
- `is_left()` and `is_right()` are `[[nodiscard]]` instance methods.
- `fold(on_left, on_right)` is the value access API. Both arrows return the
  same result type; there is no `common_type` conversion and no `get()` API.
- Copying the active `EitherValue` copies its storage. For boxed payloads this
  shares the underlying `shared_ptr`.

## Names and construction

- `Left<L, R>` and `Right<L, R>` are aliases of `Either<L, R>` with the same
  parameter order. They are return-type names, not constructors.
- Static `Either<L, R>::left/right` construct explicitly typed Either values.
- Free lowercase factories `fp::kernel::ops::left/right` infer the branch type
  and default the other side to `Nothing`. The free factories and predicates
  `is_left`/`is_right` are defined in `fp/data/either.h`:
  - `left(10)` has type `Left<int, Nothing>` (`Either<int, Nothing>`).
  - `right("misha")` has type `Right<Nothing, String>`
    (`Either<Nothing, String>`).
- An explicit opposite-side type gives a full Either, e.g.
  `left<String>(10)` is `Either<int, String>`.
- `test/src/data/either.cpp` statically checks factory return types and tests
  default and explicit opposite-side type construction. Those factory tests
  exercise both free predicates for each branch; use the free ops rather than
  the instance predicates when testing this public API.

## Functor instance

- `Functor<data::Either>` is specialized in `namespace fp::core` in
  `fp/data/either.h`.
- Mapping a `Left` leaves its payload unchanged while producing the correctly
  retyped `Either<L, B>`. Mapping a `Right` applies the function.
- For a type-changing map, the outer C++ type must be `Either<L, B>`; returning
  the original `Either<L, A>` is impossible when `A` and `B` differ. The Left
  implementation copies the active `EitherValue`, so boxed storage is shared.
- Exercise this through free `fmap`, which dispatches both unary and binary
  instances. Tests are in `test/src/data/either.cpp`.

## Applicative instance

- `Applicative<data::Either>` is specialized in `namespace fp::core` in
  `fp/data/either.h`.
- Both operands must use the same `L`: `Either<L, A -> B>` and `Either<L, A>`.
- A Right function applied to a Right value produces a Right result. A Left
  short-circuits; if both are Left, the function-side Left wins because `ap`
  evaluates the function container first.
- Exercise this through free `ap`; its dispatch supports binary instances.
  Tests cover Right/Right, Left function, and Left value cases.

## Current status

- `Either` construction, fold, binary Functor, and binary Applicative are
  implemented and covered in `test/src/data/either.cpp`.
- The test target builds, and all 8 tests selected by
  `./build/test/fp++_test --gtest_filter='Data_Either.*'` passed on 2026-12-13.
- Free factories and predicates live in `namespace fp::kernel::ops` while
  remaining defined in `fp/data/either.h`.

## Current boundary

There is not yet an Either `flatMap`/Monad instance. Its branch behavior and
the typeclass architecture decision are tracked in [flat_map.md](flat_map.md).
