<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Type system

**Who let the Cats out?!**

> **Draft**

[Operations](operations.md) · [Value system](value-system.md) ·
[Typeclass HOWTO](dev/typeclass-howto.md)

## Data types

| [`fp::data`](../fp/data/types.h) | Meaning |
| --- | --- |
| `Unit` | One value, `unit()`. Use it when the result carries no information. |
| `Nothing` | No value. Marks the unspecified branch of `Either`. |
| `Pair<A, B>`, `Tuple<Ts...>` | A product holds all its fields. |
| [`Either<L, R>`](../fp/data/either.h) | A sum holds one branch, Left or Right. |
| `Array<A, N>`, `Matrix<A, R, C>`, `Vector<A>` | Fixed length, fixed dimensions or variable length. |
| `String` | Text. |

## Hierarchy

- **Type constructor** — `Reading` takes a type `A` and produces `Reading<A>`.
- **Typeclass** — operations and laws for a constructor `F`, e.g. `Functor`.
- **Instance** — the implementation for a specific `F`, e.g. `Functor<Reading>`.

`Pointed` and `Functor` are independent. `Apply` extends `Functor`.
`Applicative` combines `Apply` and `Pointed`.

| Typeclass | Concept | Free call | Purpose |
| --- | --- | --- | --- |
| [Pointed](../fp/core/pointed.h) | [`IsPointed`](../fp/kernel/traits/is_pointed.h) | [`pure<F>(a)`](operations.md#construction-and-access) | Lift a value into `F`. |
| [Functor](../fp/core/functor.h) | [`IsFunctor`](../fp/kernel/traits/is_functor.h) | [`fmap(f)(fa)`](operations.md#mapping) | Transform the value with `f :: A -> B`. |
| [Apply](../fp/core/apply.h) | [`IsApply`](../fp/kernel/traits/is_apply.h) | [`ap(ff)(fa)`](operations.md#applying-and-combining) | Apply a function already in `F`. |
| [Applicative](../fp/core/applicative.h) | [`IsApplicative`](../fp/kernel/traits/is_applicative.h) | `ap`, `pure` | Combine application and construction. |
| [Monad](../fp/core/monad.h) | [`IsMonad`](../fp/kernel/traits/is_monad.h) | [`flatMap(k)(fa)`](operations.md#sequencing) | Chain a step `k :: A -> F<B>`. |

Try all four calls in the [`Reading` example](user-manual.md#start-with-a-value).

```cpp
auto inc = [](int x) { return x + 1; };
auto next = [inc](int x) { return pure<Reading>(inc(x)); };
auto fa = pure<Reading>(41);
auto ff = pure<Reading>(inc);

assert(extract(fmap(inc)(fa)) == 42);
assert(extract(ap(ff)(fa)) == 42);
assert(extract(flatMap(next)(fa)) == 42);
```

## Instances and storage

| Default unary instance | Implementation |
| --- | --- |
| `Pointed<F>::pure(x)` | Construct `F<cast<T>>` with [default storage](dev/storage.md). |
| `Functor<F>::map(f, fa)` | `pure<F>(f(extract(fa)))` |
| `Apply<F>::ap` | Map the function extracted from `ff` over `fa`. |
| `Applicative<F>` | Inherit `ap` from `Apply<F>` and delegate construction to `pure<F>`. |
| `Monad<F>::flatMap` | `k(extract(fa))` |

[`Either<L, A>`](operations.md#either) specialises `Functor` and `Apply`.
Both operate on Right and keep `L` fixed. A Left skips the function.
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
- Optional [method mixins](architecture.md#mixins-and-the-cost-of-method-syntax)
  delegate to free functions.

| Mixin for `F<A>` | Supplies |
| --- | --- |
| [`WithFunctor`](../fp/kernel/mixins/with_functor.h) | `.map`, plus `.as`, `.discard`, `.fproduct` |
| [`WithApply`](../fp/kernel/mixins/with_apply.h) | `.ap`, plus `.map2`, `.product`, `.zip`, `.zipWith`, `.andThen`, `.before` |
| [`WithMonad`](../fp/kernel/mixins/with_monad.h) | Both method families above, plus `.flatMap` |

## Laws

Concepts check expressions. [Property tests](dev/testing.md#laws-and-generated-inputs)
check behaviour.

| Typeclass | Laws |
| --- | --- |
| [Functor](../fp/laws/functor_laws.h) | Identity preserves the exact type and value. `fmap(g)(fmap(f)(fa))` agrees with `fmap(pipe(f, g))(fa)`. |
| Apply | Associativity. Combining `(a, b)` with `c` agrees with combining `a` with `(b, c)` after regrouping. |
| [Applicative](../fp/laws/applicative_laws.h) | Identity, homomorphism, interchange and composition. |
| [Monad](../fp/laws/monad_laws.h) | `pure` is a left and right identity for `flatMap`. Chaining is associative. |

The linked law checks compare extracted values. [Apply tests](../test/src/core/apply.cpp)
cover `ap` and `map2`. There is no separate `ApplyLaws` suite.

## Planned split — FlatMap

Today, `Monad<F>` supplies `flatMap` and requires `IsApplicative<F>`.

```mermaid
flowchart LR
    F["Functor · map"] -->|"+ ap"| A["Apply"]
    A --> P["Applicative"]
    T["Pointed · pure"] --> P
    A -->|"+ flatMap"| B["FlatMap"]
    P --> M["Monad"]
    B --> M
```

- `FlatMap<F>` will support associative chaining without requiring `pure`.
- Free `flatMap` will require `IsFlatMap<F>`. `WithFlatMap<FA>` will supply `.flatMap`.
- `Monad<F>` will combine `Applicative<F>` and `FlatMap<F>` with no new
  primitives. Its [identity laws](#laws) require `pure`.
