<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# FP++ Styleguide

## Naming Conventions

### Type Parameters

| Kind                        | Convention       | Examples            |
| --------------------------- | ---------------- | ------------------- |
| Simple type                 | Capitals from A  | `A`, `B`, `C`       |
| Typeclass                   | Capitals from F  | `F`, `G`, `H`       |
| Typeclass instance          | Typeclass + type | `FA`, `FB`, `FC`    |
| Function                    | `*n`             | `Fn`, `Gn`, `Hn`    |
| Typeclass function instance | Two capitals     | `FFn`, `FGn`, `GFn` |

### Concepts / Traits

* **One predicate, one concept.** Define the check once in an
  `inline constexpr bool` trait. Its matching concept uses that trait directly.
* **Combined predicates, combined concepts.** When a trait combines predicates
  with `&&` or `||`, combine their concepts with the same operators and
  grouping. This preserves constraint subsumption so overload resolution can
  select the more specific overload.

```cpp
template <typename A>
concept IsFixedArray = is_fixed_array<A>;

template <typename A>
concept IsInitList = is_init_list<A>;

template <typename A>
inline constexpr bool is_array_like = is_fixed_array<A> || is_init_list<A>;

template <typename A>
concept IsArrayLike = IsFixedArray<A> || IsInitList<A>;
```

* Type constructor concepts include `IsFunctor<F>`,
  `IsApplicative<F>` and `IsMonad<F>`.
* Instance concepts describe available methods, as in `HasMap<FA>`,
  `HasAp<FA>` and `HasFlatMap<FA>`.
* Mixins use the `With` prefix, as in `WithPure<FA>`, `WithFunctor<FA>`
  and `WithApplicative<FA>`.

### Free Functions

* camelCase, verb-first: `flatMap`, `fmap`, `andThen`, `zipWith`
* Exception — short mathematical primitives stay lowercase: `ap`, `pure`, `flip`, `lift`, `curry`

### Core Structs

* PascalCase, noun: `Functor<F>`, `Applicative<F>`, `Monad<F>`

### Law Structs
* `SomethingLaws` — always a struct
* `Something` can be a typeclass, a free function, or an operator:
   - `FunctorLaws`, `MonadLaws`
   - `FlipLaws`, `ComposeLaws`, `PipeLaws`

## Namespaces

| Namespace            | Purpose                         |
| -------------------- | ------------------------------- |
| `fp::core`           | Typeclass structs               |
| `fp::kernel::ops`    | Free functions                  |
| `fp::kernel::traits` | Concepts                        |
| `fp::kernel::mixins` | CRTP mixins                     |
| `fp::internal::meta` | Type machinery — not public API |
| `fp::laws`           | Law structs                     |

## Include Guards

* `__FP_*` — internal, do not define or manipulate externally
* `FP_*` — public, user-facing feature flags, e.g. `FP_PLUS_PLUS_TESTING`

## Internal Helpers

* `__name` in anonymous namespace — private implementation detail, not part of
  public API
* Do not reference or manipulate anything prefixed with `__`

## Function Arguments

* `const&` for container args
* `&&` + `std::forward` for function args

## Constraints

* Only operations in `fp/kernel/ops` combine `cast` with `is_*` traits and
  `Is*` concepts.
* Static typeclass methods in `fp/core` assume their type arguments are
  already valid and use them as supplied.
* Concept constraints on free function templates go into `requires` clause, not
  into template parameter list
* Constraints on lambda bodies go in trailing `requires` on the inner lambda, not
  on the outer
* Check constraints on **unwrapped** functions, not wrapped containers — as early
  as possible

## Arrows

* For `A -> B`, use `A` directly when it is in scope. Otherwise, use
  `type_arg<FA>` for unary types and an explicit one-based position for
  multiple arguments. For example, `type_arg<Either<L, A>, 2>` selects `A`.
  The factory `pure<F>(x)` normalises its input when choosing the container
  type. `type_arg` preserves each argument exactly.
* `IsArrow<Fn, A>` and `arrow_result<Fn, A>` both model invocation of
  `std::decay_t<Fn>` with `const A&`. Reject `void` and preserve the exact
  result type, including references. Normalise a result when storing it.
* `IsSparrow<Fn, A, B>` checks `A -> B -> C` one arrow at a time.
* `dollar`, `pipe` and `compose` forward arguments directly. Check the
  invocation with the value category actually passed to each function.

## Comments

* Every op/function gets a Haskell-style type signature comment:
    ```cpp
    // flatMap :: Monad F => (A -> F<B>) -> F<A> -> F<B>
    // curry  :: ((A, B) -> C) -> A -> B -> C
    // flip :: (A -> B -> C) -> B -> A -> C
    ```
* All other comments if not one-liners are /* block */

## General Principles

* Laws use free functions (`kernel::ops::`), not `core::` structs directly
* No redundant `Has*` traits for derivatives — if `HasAp<FA>` is satisfied,
  `WithApplicative` guarantees the rest
* `IsSparrow` (A -> B -> C) is enforced transitively: `IsArrow` in the outer
  call + `IsArrow` in `fmap` compose without needing `B` in scope
* Uncurried functions are not idiomatic — use `curry` to adapt them
