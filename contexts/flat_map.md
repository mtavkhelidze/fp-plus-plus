# FlatMap and Monad context

## Established semantics and laws

- `flatMap(f)(fa)` sequences a computation by passing the value inside `fa` to
  `f`, which returns another value in the same effect constructor.
- Monad primitives are `pure` and `flatMap`; `flatten` is derivable as
  `flatMap(identity)`.
- Laws:
  1. Left identity: `flatMap(f)(pure(a)) == f(a)`.
  2. Right identity: `flatMap(pure)(fa) == fa`.
  3. Associativity:
     `flatMap(g)(flatMap(f)(fa)) == flatMap(x => flatMap(g)(f(x)))(fa)`.
- `fish` (Kleisli composition) is deferred until there is a need for it.
  The implementation remains in `fp/kernel/ops/fish.h`, but its umbrella include
  and test registration are disabled.

## Existing implementation snapshot

- `fp/core/monad.h` defines generic `core::Monad<F>::flatMap`, constrained by
  `IsApplicative<F>`. Its implementation extracts a value and calls the
  function, which is suitable for simple unary wrappers.
- `fp/kernel/ops/flatMap.h` provides a curried free `flatMap`, checks a
  Kleisli-arrow result, and delegates to `core::Monad<F>`.
- `IsMonad`, `HasFlatMap`, `WithMonad`, `MonadLaws`, and the `StructMonad`
  fixture/tests exist for unary constructors.
- The current free `flatMap`, traits, and mixin are unary. There is no
  `core::FlatMap` class, no free `flatten`, and no `.flatten()` mixin method.
- `>>=` remains reserved for `flatMap`; the syntax operator is not implemented.
- There are no separate `HasFlatten` or `HasJoin` traits; derived operations
  should be gated by their titular operation's capability.
- `MonadLaws` use the free operations. Keep law definitions independent of
  trait checks; the free operations own those checks.

## Open typeclass decision

Earlier discussion considered a separate `core::FlatMap<F>` typeclass with
generic `Monad<F>` requiring it. That has not been implemented or finalized.
The current tree uses `core::Monad<F>::flatMap`. The current Either plan names a
`FlatMap<Either>` specialization in `fp::core`, so the next design decision is
whether to introduce that separate typeclass and make generic Monad require it,
or to specialize the existing `Monad<Either>` instead.

## Current next step

Either's construction, `fold`, Functor, and Applicative work is in place and
covered in `test/src/data/either.cpp`. Before implementing its FlatMap behavior,
settle the open typeclass decision above, then extend `flatMap`'s free-function
dispatch and relevant traits to binary constructors. Do not start Either's
instance until that architecture choice is explicit.

## Either-specific requirements

For `Either<L, A>`:

- A Left must be returned as a Left with the same `L`; the binder is not called.
- For a Right, call the binder and return its `Either<L, B>` result.
- The binder's result must retain the same left type `L`.
- Extend the free-function and trait dispatch to support binary instances,
  following the binary `fmap`/`ap` work.
- Add tests through free `flatMap` for Left propagation, Right binding,
  preserved error type, and proof that the binder is skipped for Left.
- Add or extend Monad law tests for an Either instance once the required
  infrastructure is in place.

## Implementation checklist

| Status | Piece | Current location / next action |
| --- | --- | --- |
| Done | Generic `Monad<F>::flatMap` | `fp/core/monad.h` |
| Done | Monad laws and unary property tests | `fp/laws/monad_laws.h`, `test/src/core/monad.cpp` |
| Done | `IsMonad<F>` and `HasFlatMap<FA>` for unary constructors | `fp/kernel/traits/is_monad.h` |
| Done | Free `flatMap` and `WithMonad::flatMap` for unary constructors | `fp/kernel/ops/flatMap.h`, `fp/kernel/mixins/with_monad.h` |
| Open | Separate `FlatMap` typeclass vs current `Monad::flatMap` | Decide before Either instance |
| Open | Binary-aware `flatMap`, constraints, and Either instance | `fp/data/either.h` plus kernel dispatch/traits |
| Not implemented | Free `flatten` and `.flatten()` | `fp/kernel/ops/flatten.h`, `WithMonad` |
| Pending | Either branch tests and law coverage | `test/src/data/either.cpp`, core laws/tests |

## Other related backlog

- A `curry` free function for adapting uncurried binary C++ functions was
  proposed, but `fp/kernel/ops/curry.h` does not currently exist.
