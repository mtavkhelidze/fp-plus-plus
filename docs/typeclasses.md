<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Typeclasses

> **Draft**

[Operations](operations.md) · [Architecture](architecture.md) ·
[Typeclass HOWTO](typeclass-howto.md)

- **Type constructor** — `F` takes a type `A` and produces a type `F<A>`, e.g. `Reading<int>`.
- **Typeclass** — operations and laws for `F`, e.g. `Functor`.
- **Instance** — the implementation for a particular `F`, e.g. `Functor<Reading>`.

## Hierarchy

Today, `Monad<F>` supplies `flatMap` and requires `IsApplicative<F>`.

| Typeclass | Concept | Free call | Purpose |
| --- | --- | --- | --- |
| [Functor](../fp/core/functor.h) | [`IsFunctor`](../fp/kernel/traits/is_functor.h) | [`fmap(f)(fa)`](operations.md#mapping) | Transform the value with `f :: A -> B`. |
| [Apply](../fp/core/apply.h) | [`IsApply`](../fp/kernel/traits/is_apply.h) | [`ap(ff)(fa)`](operations.md#applying-and-combining) | Apply a function already in `F`. |
| [Applicative](../fp/core/applicative.h) | [`IsApplicative`](../fp/kernel/traits/is_applicative.h) | [`pure<F>(a)`](operations.md#construction-and-access) | Lift a plain value into `F`. |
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

### Planned split — FlatMap

```mermaid
flowchart LR
    F["Functor · map"] -->|"+ ap"| A["Apply"]
    A -->|"+ pure"| P["Applicative"]
    A -->|"+ flatMap"| B["FlatMap"]
    P --> M["Monad"]
    B --> M
```

- `FlatMap<F>` will support associative chaining without requiring `pure`.
- Free `flatMap` will require `IsFlatMap<F>`. `WithFlatMap<FA>` will supply `.flatMap`.
- `Monad<F>` will combine `Applicative<F>` and `FlatMap<F>` with no new
  primitives. Its [identity laws](#laws) require `pure`.

## Instances and storage

| Default unary instance | Implementation |
| --- | --- |
| `Functor<F>::map` | `pure<F>(f(extract(fa)))` |
| `Apply<F>::ap` | Map the function extracted from `ff` over `fa`. |
| `Applicative<F>` | Inherit `ap` from `Apply<F>` and delegate construction to `pure<F>`. |
| `Monad<F>::flatMap` | `k(extract(fa))` |

[Custom instances](typeclass-howto.md#supply-custom-behaviour) can support
`fmap`, `ap` and `map2` without `pure`, `extract` or FP++ storage.
[`Either<L, A>`](operations.md#either) supports free `fmap` and `ap` with
`L` fixed. FP++ currently restricts `map2` and `flatMap` to unary constructors.

## Concepts and mixins

- `IsFunctor<F>` checks the instance. `HasMap<F<A>>` checks the method.
- `pure<F>(a)` needs only `HasPure`. `IsApplicative<F>` also requires `IsApply<F>`.
- Optional [method mixins](architecture.md#mixins-and-the-cost-of-method-syntax)
  delegate to free functions. Add `WithPure` separately for storage.

| Mixin for `F<A>` | Supplies |
| --- | --- |
| [`WithFunctor`](../fp/kernel/mixins/with_functor.h) | `.map`, plus `.as`, `.discard`, `.fproduct` |
| [`WithApply`](../fp/kernel/mixins/with_apply.h) | `.ap`, plus `.map2`, `.product`, `.zip`, `.zipWith`, `.andThen`, `.before` |
| [`WithMonad`](../fp/kernel/mixins/with_monad.h) | Both method families above, plus `.flatMap` |
| [`WithPure`](../fp/kernel/mixins/with_pure.h) | [Default storage](storage.md), static `pure` and `extract` |

## Laws

Concepts check expressions. [Property tests](testing.md#laws-and-generated-inputs)
check behaviour.

| Typeclass | Laws |
| --- | --- |
| [Functor](../fp/laws/functor_laws.h) | Identity preserves the value. Mapping twice equals mapping the composition. |
| Apply | Associativity. Combining `(a, b)` with `c` agrees with combining `a` with `(b, c)` after regrouping. |
| [Applicative](../fp/laws/applicative_laws.h) | Identity, homomorphism, interchange and composition. |
| [Monad](../fp/laws/monad_laws.h) | `pure` is a left and right identity for `flatMap`. Chaining is associative. |

The linked law checks compare extracted values. [Apply tests](../test/src/core/apply.cpp)
cover `ap` and `map2`. There is no separate `ApplyLaws` suite.
