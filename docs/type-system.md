<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Type system

**Who let the Cats out?!**

> **Draft**

[Operations](operations.md) · [Value system](value-system.md) ·
[Typeclass HOWTO](dev/typeclass-howto.md)

## Hierarchy

```mermaid
flowchart LR
    T["Pointed · pure"] --> P["Applicative"]
    F["Functor · fmap"] --> A["Apply · ap"]
    A --> P
    P --> M["Monad"]
    A -.-> B["FlatMap · flatMap"]
    B -.-> M
    F -.-> C["CoflatMap · coflatMap"]
    C -.-> W["Comonad"]
    E["Copointed · extract"] -.-> W
    M -.-> D["Bimonad"]
    W -.-> D
    classDef planned stroke-dasharray:5 4
    class B,C,W,D planned
```

Read each arrow as “is required by”. Solid lines show the current
hierarchy. Dashed lines and borders mark [planned additions](#planned-hierarchy).

- `Pointed`, `Functor` and `Copointed` are independent.
- `Apply` adds `ap` to `Functor`. `Applicative` combines `Apply` and `Pointed`.
- Today, `Monad` adds `flatMap` to `Applicative`.

### Typeclasses and operations

- **Typeclass** — operations and laws for a constructor `F`, e.g. `Functor`.
- **Type constructor** — `Id` takes a type `A` and produces `Id<A>`.
- **Instance** — the implementation for a specific `F`, e.g. `Functor<Id>`.

**[Free functions](operations.md) are the only supported entry points to
typeclass capabilities.** They check arguments and provide currying.
Mixin methods and operators delegate to free functions.

Use `fmap(f)(fa)` or `fa.map(f)`. Calling `core::Functor<F>::map(f, fa)`
directly bypasses the checks in `fmap`.

| Typeclass                               | Concept                                                 | Free call                                              | Purpose                                 |
| --------------------------------------- | ------------------------------------------------------- | ------------------------------------------------------ | --------------------------------------- |
| [Pointed](../fp/core/pointed.h)         | [`IsPointed`](../fp/kernel/traits/is_pointed.h)         | [`pure<F>(a)`](operations.md#construction-and-access)  | Lift a value into `F`.                  |
| [Copointed](../fp/core/copointed.h)     | [`IsCopointed`](../fp/kernel/traits/is_copointed.h)     | [`extract(fa)`](operations.md#construction-and-access) | Read a guaranteed value.                |
| [Functor](../fp/core/functor.h)         | [`IsFunctor`](../fp/kernel/traits/is_functor.h)         | [`fmap(f)(fa)`](operations.md#mapping)                 | Transform the value with `f :: A -> B`. |
| [Apply](../fp/core/apply.h)             | [`IsApply`](../fp/kernel/traits/is_apply.h)             | [`ap(ff)(fa)`](operations.md#applying-and-combining)   | Apply a function already in `F`.        |
| [Applicative](../fp/core/applicative.h) | [`IsApplicative`](../fp/kernel/traits/is_applicative.h) | `ap`, `pure`                                           | Combine application and construction.   |
| [Monad](../fp/core/monad.h)             | [`IsMonad`](../fp/kernel/traits/is_monad.h)             | [`flatMap(k)(fa)`](operations.md#sequencing)           | Chain a step `k :: A -> F<B>`.          |

### From Functor to Monad

Given `increment :: int -> int`, `Functor`, `Applicative` and `Monad` provide
three equivalent ways to construct a function of type `Id<int> -> Id<int>`.

```cpp
auto increment = [](int x) { return x + 1; };
auto by_map = fmap(increment);
auto by_ap = ap(pure<Id>(increment));
auto by_flat_map = flatMap(lift<Id>(increment));

auto fa = pure<Id>(41);
assert(extract(by_map(fa)) == 42);
assert(extract(by_ap(fa)) == extract(by_map(fa)));
assert(extract(by_flat_map(fa)) == extract(by_map(fa)));
```

## Instances and storage

### Id as the reference for defaults

**Together, the default instances implement the identity monad
[`Id`](../fp/data/id.h).** Its entire context is one guaranteed value.
`pure<Id>` wraps the value and `extract` reads it.

Default `Pointed` and `Copointed` use [`EnableStorage`](dev/storage.md)
to store and read that value. The other defaults build on these operations.
`Id` adds [mixins](#concepts-and-mixins) for method syntax.

These dependencies belong to the defaults. Custom instances need only
satisfy their typeclass contracts. Concepts check the required operations
and parent typeclasses.

### Default instances

| Default unary instance      | Implementation                                                       |
| --------------------------- | -------------------------------------------------------------------- |
| `Pointed<F>::pure(x)`       | Construct `F<cast<T>>` with [default storage](dev/storage.md).       |
| `Copointed<F>::extract(fa)` | Require `IsPointed<F>` and read the stored `A` as `const A&`.        |
| `Functor<F>::map(f, fa)`    | `pure<F>(f(extract(fa)))`                                            |
| `Apply<F>::ap`              | Map the function extracted from `ff` over `fa`.                      |
| `Applicative<F>`            | Inherit `ap` from `Apply<F>` and delegate construction to `pure<F>`. |
| `Monad<F>::flatMap`         | `k(extract(fa))`                                                     |

### Custom instances

The default `Copointed` requires `IsPointed<F>`. A
[custom `Copointed` instance](../test/src/core/copointed.cpp) can read
an existing value without `pure`.

The default `map` rebuilds the result from the value alone.
[`Either<L, A>`](operations.md#either) specialises `Functor` and `Apply`
to preserve the branch. Both operate on Right and keep `L` fixed.
A Left skips the function. `Either` omits `extract` because it cannot
guarantee an `A` and provides `fold` to handle both branches.

FP++ currently restricts `map2` and `flatMap` to unary constructors.

[Define your own instances](dev/typeclass-howto.md#supply-custom-behaviour)
to support `fmap`, `ap` and `map2` without `pure`, `extract` or FP++ storage.

## Concepts and mixins

- `IsFunctor<F>` checks that mapping `Unit -> String` changes the final
  type argument and preserves the first for a binary instance.
  `HasMap<F<A>>` checks the method.
- `IsPointed<F>` checks `Unit -> F<Unit>`. The free operation checks each
  actual input and its exact result type. Construction requires neither
  extraction nor mapping. See the [Pointed tests](../test/src/core/pointed.cpp).
- `IsCopointed<F>` checks that the instance reads a `const Unit&` from
  `const F<Unit>&`. [`HasExtract<F<A>>`](../test/src/kernel/mixins/with_copointed.cpp)
  checks that `fa.extract()` returns `const A&`.
- Optional [method mixins](architecture.md#mixins-and-the-cost-of-method-syntax)
  delegate to free functions.

| Mixin for `F<A>`                                        | Supplies                                                                   |
| ------------------------------------------------------- | -------------------------------------------------------------------------- |
| [`WithCopointed`](../fp/kernel/mixins/with_copointed.h) | `.extract`                                                                 |
| [`WithFunctor`](../fp/kernel/mixins/with_functor.h)     | `.map`, plus `.as`, `.discard`, `.fproduct`                                |
| [`WithApply`](../fp/kernel/mixins/with_apply.h)         | `.ap`, plus `.map2`, `.product`, `.zip`, `.zipWith`, `.andThen`, `.before` |
| [`WithFlatMap`](../fp/kernel/mixins/with_flat_map.h)    | `.flatMap`                                                                 |
| [`WithMonad`](../fp/kernel/mixins/with_monad.h)         | Combines `WithFunctor`, `WithApply` and `WithFlatMap`.                     |

## Laws

Concepts check expressions. [Property tests](dev/testing.md#laws-and-generated-inputs)
check behaviour.

| Typeclass                                    | Laws                                                                                                    |
| -------------------------------------------- | ------------------------------------------------------------------------------------------------------- |
| [Functor](../fp/laws/functor_laws.h)         | Identity preserves the exact type and value. `fmap(g)(fmap(f)(fa))` agrees with `fmap(pipe(f, g))(fa)`. |
| Apply                                        | Associativity. Combining `(a, b)` with `c` agrees with combining `a` with `(b, c)` after regrouping.    |
| [Applicative](../fp/laws/applicative_laws.h) | Identity, homomorphism, interchange and composition.                                                    |
| [Monad](../fp/laws/monad_laws.h)             | `pure` is a left and right identity for `flatMap`. Chaining is associative.                             |

The linked law checks compare extracted values. [Apply tests](../test/src/core/apply.cpp)
cover `ap` and `map2`. There is no separate `ApplyLaws` suite.

### Compatibility laws

When two operations express the same function, they must agree on the
result type and value for every input in their common domain.

| Instances                          | Functions that agree                                | Example                                              |
| ---------------------------------- | --------------------------------------------------- | ---------------------------------------------------- |
| Compatible `Pointed` and `Functor` | `lift<F>(f)` and `fmap(f) ∘ pure<F>` on FP++ values | [lift](../test/src/kernel/ops/lift.cpp)              |
| `Applicative`                      | `fmap(f)` and `ap(pure<F>(f))` on `F<A>`            | [Applicative laws](../test/src/core/applicative.cpp) |
| `Monad`                            | `fmap(f)` and `flatMap(lift<F>(f))` on `F<A>`       | [Monad laws](../test/src/core/monad.cpp)             |

See [Lifting a function](operations.md#lifting-a-function) for the difference
between `lift<F>(f)` and `fmap(f)`.

## Data types

| [`fp::data`](../fp/data/data.h)               | Meaning                                                                     |
| --------------------------------------------- | --------------------------------------------------------------------------- |
| [`Id<A>`](../fp/data/id.h)                    | One guaranteed value. Uses the [default instances](#instances-and-storage). |
| [`Either<L, R>`](../fp/data/either.h)         | A sum holds one branch, Left or Right.                                      |
| `Nothing`                                     | No value. Marks the unspecified branch of `Either`.                         |
| `Unit`                                        | One value, `unit()`. Use it when the result carries no information.         |
| `Pair<A, B>`, `Tuple<Ts...>`                  | A product holds all its fields.                                             |
| `Array<A, N>`, `Matrix<A, R, C>`, `Vector<A>` | Fixed length, fixed dimensions or variable length.                          |
| `String`                                      | Text.                                                                       |

## Planned hierarchy

- `FlatMap` adds `flatMap` to `Apply` so sequencing can work without `pure`.
- `Monad` combines `Applicative` and `FlatMap`. The [identity laws](#laws)
  require `pure`.
- `CoflatMap` adds [`coflatMap`](#what-does-coflatmap-do) to `Functor`.
- `Comonad` combines `Copointed` and `CoflatMap`. It reuses `extract`.
  Mapping `f` must agree with `coflatMap(pipe(extract, f))`.
- [`Bimonad`](https://typelevel.org/cats/typeclasses/bimonad.html) combines
  `Monad` and `Comonad` with additional laws. In particular,
  `extract(pure<F>(a))` must give back the FP++ value `a`.

### What does coflatMap do?

```text
fmap      :: (A    -> B) -> F<A> -> F<B>
coflatMap :: (F<A> -> B) -> F<A> -> F<B>
duplicate = coflatMap(identity)
```

`fmap` gives the function one value. `coflatMap` gives it the context
at each position. For `Id` there is one position. For a
[Cats non-empty list](https://typelevel.org/cats/typeclasses/comonad.html),
each position sees the suffix that starts there.

```text
xs                     = [2, 3, 5]
extract(xs)            = 2
duplicate(xs)          = [[2, 3, 5], [3, 5], [5]]
coflatMap(sum)(xs)     = [10, 8, 5]
coflatMap(extract)(xs) = [2, 3, 5]
```

Taking the head of each suffix recovers the original list. This is the
comonad law `coflatMap(extract) = identity`.

In Haskell, [`Data.Copointed`](https://hackage-content.haskell.org/package/pointed-5.0.5/docs/Data-Copointed.html)
calls the read operation `copoint`. The separate
[`Comonad` class](https://hackage.haskell.org/package/comonad/docs/Control-Comonad.html)
provides `extract`. Its `extend` corresponds to `coflatMap`.
