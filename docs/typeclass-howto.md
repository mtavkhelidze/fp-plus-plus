<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 SPDX-License-Identifier: MIT
-->

# Typeclass HOWTO

> **Draft**

[FP++](../README.md) · [Architecture](architecture.md) ·
[Styleguide](styleguide.md) · [Testing](testing.md)

Start with the free function you want people to call. If the operation
already exists, supply an instance for your type. If you can express the
operation in terms of existing functions, write a derivative. Introduce
a new typeclass when different constructors need to supply their own
meaning for a primitive.

This chapter gives two separate C++20 programs. The first extends
`fmap`. The second builds a small typeclass outside FP++ and shows
where its pieces would belong in the library.

## Add an instance

### Check the default first

For a unary type with the usual single-value semantics, the
[default functor](../fp/core/functor.h) can often do all the work.
The [README](../README.md#one-computation-three-ways) defines `Reading<A>`
with two bases.

- `WithPure<Reading<A>>` supplies the `pure` and `extract` used by the
  default implementation. With just this base, `fp::fmap` already works.
- `WithFunctor<Reading<A>>` supplies `.map` and the derived methods.
  These delegate to free functions. Adding the method changes no
  dispatch rules.

Before writing a specialisation, try a type-changing call. The test
fixtures in [fp_test.h](../test/include/fp_test.h) demonstrate which
bases each method family needs.

### Supply custom behaviour

Suppose a type owns its payload directly and deliberately offers no
`pure` or `extract`. This standalone example follows the
[opaque functor test](../test/src/kernel/mixins/with_functor.cpp).

```cpp
#include <fp/fp.h>

#include <cassert>
#include <functional>
#include <type_traits>
#include <utility>

namespace app {
template <typename A>
struct Sample : fp::kernel::mixins::WithFunctor<Sample<A>> {
    A payload;

    // @sig: Sample :: A -> Sample<A>
    explicit Sample(A value) : payload(std::move(value)) {}
};
}  // namespace app

namespace fp::core {
template <>
struct Functor<app::Sample> {
    // @sig: map :: (A -> B) -> Sample<A> -> Sample<cast<B>>
    template <typename Fn>
    static auto map(Fn&& f) {
        return [f = std::forward<Fn>(f)]<typename A>(
            const app::Sample<A>& fa
        ) requires internal::meta::arrow::IsArrow<Fn, A> {
            using B = internal::meta::arrow::arrow_result<Fn, A>;
            return app::Sample<fp::cast<B>>{std::invoke(f, fa.payload)};
        };
    }
};
}  // namespace fp::core

int main() {
    namespace traits = fp::kernel::traits;
    using app::Sample;
    static_assert(traits::is_functor<Sample>);
    static_assert(traits::has_map<Sample<int>>);
    static_assert(!traits::has_pure<Sample<int>>);
    static_assert(!traits::has_extract<Sample<int>>);

    Sample<int> input{-3};
    auto classify = [](int c) { return c <= 0 ? "freezing" : "warm"; };
    auto output = fp::fmap(classify)(input);
    static_assert(std::is_same_v<decltype(output), Sample<fp::String>>);
    assert(output.payload == "freezing");
    assert(input.map(classify).payload == output.payload);
    assert(fp::as(42)(input).payload == 42);
}
```

The specialisation lives in `fp::core` and is visible before the first
probe or use of `Functor<app::Sample>`. The first call captures the
function. The second knows the payload type and constructs a new
`Sample`. `arrow_result` gives the exact return type and `cast` selects
the stored type. The constructor must still be able to accept the value.
This simple implementation supports results convertible to that payload.

The existing [`fmap`](../fp/kernel/ops/fmap.h), [`as`](../fp/kernel/ops/as.h)
and [`WithFunctor`](../fp/kernel/mixins/with_functor.h) need no changes.
For a type without methods, omit the mixin and its method assertions.
The free operations still dispatch to the specialisation.

### Test the meaning of the instance

Add these checks inside `main` above. Identity should leave the observed
value unchanged. Mapping a composition should agree with mapping each
function in turn.

```cpp
assert(fp::fmap(fp::identity)(input).payload == input.payload);
auto label = [](int n) { return fp::String(n <= 0 ? "cold" : "warm"); };
auto width = [](const fp::String& s) { return s.size(); };
auto steps = fp::fmap(width)(fp::fmap(label)(input));
auto combined = fp::fmap(fp::pipe(label, width))(input);
assert(steps.payload == combined.payload);
```

These laws compare `payload` because the type owns its representation.
The shipped [`FunctorLaws`](../fp/laws/functor_laws.h) use `extract`
for equality. They work for `Reading`. A type like `Sample` needs its
own observation, and `Either` can use `fold`. Make the observation explicit
so a law test doesn't impose an unrelated storage interface.

### A binary instance

Study [`Functor<Either>`](../fp/data/either.h) for the next step.
The free operation selects the last type argument. The specialisation
preserves `L` and returns `Either<L, cast<B>>`. On Left it carries the
original error into the new result and skips the function. On Right it
invokes the function. Check both paths, including a change of right type,
as in [the Either tests](../test/src/data/either.cpp).

An instance alone cannot widen a unary free operation. Check the
template parameter list, traits, method probes and laws before promising
support for a second type argument.

## Introduce a typeclass

**Teaching example.** The rest of this chapter defines `demo::Comonad`
in an application. FP++ does not ship `Comonad` or `duplicate`. Put the
following blocks in order in a fresh file.

We already know how to extract a reading. Now we want a primitive that
makes the whole reading available as the next payload. Its signature
is `duplicate :: F<A> -> F<F<A>>`. A one-value reading can simply put
itself into another reading. A richer context might need a different
implementation.

### 1. Define the primitive and a concrete instance

```cpp
#include <fp/fp.h>

#include <cassert>
#include <concepts>
#include <type_traits>
#include <utility>

namespace demo {
template <typename A>
struct Reading;

template <template <typename> typename F>
struct Comonad;

template <>
struct Comonad<Reading> {
    // @sig: duplicate :: Reading<A> -> Reading<Reading<A>>
    template <typename A>
    static auto duplicate(const Reading<A>& fa) {
        return fp::pure<Reading>(fa);
    }
};
```

The forward declaration lets us name the specialisation now and define
the concrete type after its optional method mixin. The primary template
has no default behaviour. An unsupported constructor has no instance.

### 2. Describe the capability and publish the free operation

```cpp
template <template <typename> typename F>
inline constexpr bool has_duplicate_instance = requires(const F<fp::Unit>& fa) {
    { Comonad<F>::duplicate(fa) } -> std::same_as<F<F<fp::Unit>>>;
};

template <template <typename> typename F>
concept HasDuplicateInstance = has_duplicate_instance<F>;

template <template <typename> typename F>
inline constexpr bool is_comonad = fp::kernel::traits::is_functor<F>
                               && fp::kernel::traits::has_extract<F<fp::Unit>>
                               && has_duplicate_instance<F>;

template <template <typename> typename F>
concept IsComonad = fp::kernel::traits::IsFunctor<F>
                 && fp::kernel::traits::HasExtract<F<fp::Unit>>
                 && HasDuplicateInstance<F>;

// @sig: duplicate :: Comonad F => F<A> -> F<F<A>>
template <template <typename> typename F, typename A>
    requires IsComonad<F>
auto duplicate(const F<A>& fa) -> F<F<A>> {
    return Comonad<F>::duplicate(fa);
}
```

`Unit` is a witness. It checks the shape of an instance at a representative
type. It cannot prove that every payload works or that the laws hold.
The conjunction uses named concepts so the compiler can see the individual
requirements during overload resolution.

### 3. Derive an operation and offer method syntax

```cpp
// @sig: extend :: Comonad F => (F<A> -> B) -> F<A> -> F<cast<B>>
template <typename Fn>
auto extend(Fn&& f) {
    return [map = fp::fmap(std::forward<Fn>(f))](const auto& fa) {
        return map(demo::duplicate(fa));
    };
}

template <typename FA>
struct WithComonad {
    // @sig: F<A>.duplicate :: F<F<A>>
    auto duplicate() const {
        return demo::duplicate(static_cast<const FA&>(*this));
    }
};

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>>,
                 fp::kernel::mixins::WithFunctor<Reading<A>>,
                 WithComonad<Reading<A>> {};

template <typename FA>
inline constexpr bool has_duplicate = requires(const FA& fa) {
    { fa.duplicate() } -> std::same_as<fp::internal::meta::rebind<FA, FA>>;
};

template <typename FA>
concept HasDuplicate = has_duplicate<FA>;
```

`extend` composes `duplicate` with `fmap`. It needs neither another
specialisation nor another implementation of mapping. `WithComonad`
performs a static downcast to the original object and calls the free
operation. It adds no state or virtual dispatch. `HasDuplicate` checks
the method separately from `IsComonad`.

### 4. State the laws and exercise the public API

For this one-value type we can compare contexts by their payloads.
Extracting the outer context after duplication should give the original.
Mapping extraction over the duplicate should also give the original.
Duplicating twice should agree with mapping duplication over a duplicate.

```cpp
template <template <typename> typename F>
struct ComonadLaws {
    // @sig: laws :: F<A> -> Bool
    template <typename A>
    static auto laws(const F<A>& fa) -> bool {
        auto twice = demo::duplicate(fa);
        auto unwrap = [](const auto& x) { return fp::extract(x); };
        auto copy = [](const auto& x) { return demo::duplicate(x); };

        auto left = demo::duplicate(twice);
        auto right = fp::fmap(copy)(twice);
        return fp::extract(fp::extract(twice)) == fp::extract(fa)
            && fp::extract(fp::fmap(unwrap)(twice)) == fp::extract(fa)
            && fp::extract(fp::extract(fp::extract(left)))
                == fp::extract(fp::extract(fp::extract(right)));
    }
};
}  // namespace demo

int main() {
    using demo::Reading;
    static_assert(demo::is_comonad<Reading>);
    static_assert(demo::has_duplicate<Reading<int>>);

    auto input = fp::pure<Reading>(-3);
    auto nested = demo::duplicate(input);
    static_assert(std::is_same_v<decltype(nested), Reading<Reading<int>>>);
    assert(fp::extract(fp::extract(input.duplicate())) == -3);

    auto classify = [](const Reading<int>& r) {
        return fp::extract(r) <= 0 ? "freezing" : "warm";
    };
    auto result = demo::extend(classify)(input);
    static_assert(std::is_same_v<decltype(result), Reading<fp::String>>);
    assert(fp::extract(result) == "freezing");
    assert(demo::ComonadLaws<Reading>::laws(input));
    assert(demo::ComonadLaws<Reading>::laws(result));
}
```

## Integrate a typeclass into FP++

When a typeclass belongs in the library, split the pieces by responsibility.
Use the [real Functor implementation](../fp/core/functor.h) as a model.

| Piece | Home | Verification |
| --- | --- | --- |
| Typeclass and default behaviour | [core](../fp/core) | Test the public primitive and its laws. |
| Concrete type and instance | [data](../fp/data) | Check type changes and each branch. |
| Constructor and method concepts | [kernel/traits](../fp/kernel/traits) | Include positive and negative witnesses. |
| Primitive and derivative free operations | [kernel/ops](../fp/kernel/ops) | Check argument order, partial application and returned types. |
| Optional methods | [kernel/mixins](../fp/kernel/mixins) | Compare method and free call on the same input. |
| Laws | [laws](../fp/laws) | Exercise free operations over generated inputs. |

Add headers to their group headers and register tests in
[test/CMakeLists.txt](../test/CMakeLists.txt). Exercise the public
include from a separate program. Add `@sig` entries to the
[operation reference](operations.md) and link working tests. The
[testing guide](testing.md) shows how to run properties and use `@fail`
for deliberately ill-formed calls.
