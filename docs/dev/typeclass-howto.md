<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Typeclass HOWTO

> **Draft**

[Type system](../type-system.md) · [Architecture](../architecture.md) ·
[Styleguide](styleguide.md) · [Testing](testing.md)

## Add an instance

Try the [default instances](../type-system.md#instances-and-storage) first.
Use a type-changing call such as the [README example](../../README.md#one-computation-five-ways).
Specialise when your type needs different behaviour.

### Supply custom behaviour

`Sample` owns its value. Define both specialisations in `fp::core`
before the first use. [`fmap`](../architecture.md#follow-one-call) checks
the call and supplies both arguments to `map`.

```cpp
#include <fp/fp.h>

#include <cassert>
#include <functional>
#include <type_traits>
#include <utility>

namespace app {
template <typename A>
struct Sample : fp::kernel::mixins::WithFunctor<Sample<A>> {
    A value;

    // @sig: Sample :: A -> Sample<A>
    explicit Sample(A a) : value(std::move(a)) {}
};
}  // namespace app

namespace fp::core {
template <>
struct Functor<app::Sample> {
    // @sig: map :: (A -> B, Sample<A>) -> Sample<cast<B>>
    template <typename Fn, typename A>
    static auto map(const Fn& f, const app::Sample<A>& fa) {
        return app::Sample{fp::pack(std::invoke(f, fa.value))};
    }
};

template <>
struct Apply<app::Sample> {
    // @sig: ap :: Sample<A -> B> -> Sample<A> -> Sample<cast<B>>
    template <typename Fn>
    static auto ap(const app::Sample<Fn>& ff) {
        return fp::fmap(ff.value);
    }
};
}  // namespace fp::core

int main() {
    namespace traits = fp::kernel::traits;
    using app::Sample;
    static_assert(traits::is_functor<Sample>);
    static_assert(traits::is_apply<Sample>);
    static_assert(!traits::is_applicative<Sample>);
    static_assert(traits::has_map<Sample<int>>);
    static_assert(!traits::is_pointed<Sample>);
    static_assert(!traits::is_copointed<Sample>);

    Sample<int> input{-3};
    auto classify = [](int c) { return c <= 0 ? "freezing" : "warm"; };
    auto output = fp::fmap(classify)(input);
    static_assert(std::is_same_v<decltype(output), Sample<fp::String>>);
    assert(output.value == "freezing");
    assert(input.map(classify).value == output.value);
    assert(fp::as(42)(input).value == 42);

    Sample<decltype(classify)> fn{classify};
    auto applied = fp::ap(fn)(input);
    static_assert(std::is_same_v<decltype(applied), Sample<fp::String>>);
    assert(applied.value == output.value);
}
```

`Apply<Sample>::ap` reuses `fmap`. Add
[`WithApply`](../type-system.md#concepts-and-mixins) for `input.ap(fn)`.

### Test the meaning of the instance

Add these [Functor law](../type-system.md#laws) checks inside `main`.

```cpp
assert(fp::fmap(fp::identity)(input).value == input.value);
auto label = [](int n) { return fp::String(n <= 0 ? "cold" : "warm"); };
auto width = [](const fp::String& s) { return s.size(); };
auto steps = fp::fmap(width)(fp::fmap(label)(input));
auto combined = fp::fmap(fp::pipe(label, width))(input);
assert(steps.value == combined.value);
```

Compare `value` directly. Use the
[shipped law checks](testing.md#laws-and-generated-inputs) when
`extract` captures the whole result.

### A binary instance

For [`Either<L, A>`](../../fp/data/either.h), keep `L` fixed when testing a
change of right type. Check [both branches](../../test/src/data/either.cpp).
Verify that the free operation, traits and laws accept the constructor's
arity before adding an instance.

## Introduce a typeclass

Use a new typeclass when a primitive needs a different implementation
for each constructor. Otherwise derive it from existing operations.

**Example.** Define `demo::Comonad` in a fresh file. Its primitive,
`duplicate :: F<A> -> F<F<A>>`, wraps the whole reading in another reading.
The demo derives Haskell's `extend` from `duplicate`. The
[planned FP++ hierarchy](../type-system.md#planned-hierarchy) goes the
other way, deriving `duplicate` from `coflatMap`. Both reuse the existing
`Copointed` instance for `extract`.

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
                               && fp::kernel::traits::is_copointed<F>
                               && has_duplicate_instance<F>;

template <template <typename> typename F>
concept IsComonad = fp::kernel::traits::IsFunctor<F>
                 && fp::kernel::traits::IsCopointed<F>
                 && HasDuplicateInstance<F>;

// @sig: duplicate :: Comonad F => F<A> -> F<F<A>>
template <template <typename> typename F, typename A>
    requires IsComonad<F>
auto duplicate(const F<A>& fa) -> F<F<A>> {
    return Comonad<F>::duplicate(fa);
}
```

`Unit` is a witness. It checks the shape of an instance at a representative
type. It cannot prove that every value type works or that the laws hold.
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
struct Reading : fp::internal::storage::EnableStorage<Reading<A>>,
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

Compare two readings by their stored values.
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

    auto classify = [](int c) { return c <= 0 ? "freezing" : "warm"; };
    auto by_map = fp::fmap(classify);
    auto read_and_classify = fp::pipe(fp::extract, classify);
    auto by_extend = demo::extend(read_and_classify);

    auto result = by_extend(input);
    static_assert(std::is_same_v<decltype(result), Reading<fp::String>>);
    assert(fp::extract(result) == "freezing");
    assert(fp::extract(result) == fp::extract(by_map(input)));
    assert(demo::ComonadLaws<Reading>::laws(input));
    assert(demo::ComonadLaws<Reading>::laws(result));
}
```

## Integrate a typeclass into FP++

When a typeclass belongs in the library, split the pieces by responsibility.
Start with the uncurried core primitive. Curry and validate at the free
operation, then probe the core instance with `is_*` and `Is...`. Test the
public call and any laws before adding optional methods, `has_*` checks
and derivatives. Skip steps that add no behaviour.

[`Pointed`](../../fp/core/pointed.h) needs no method mixin.
[`Id`](../../fp/data/id.h) uses the default instance with `EnableStorage`
as its first base. A [custom instance](../../test/src/core/pointed.cpp)
can use its own storage. Its `pure` receives the original argument.
Use `fp::pack` to produce the value of type `fp::cast<T>`.

For [`Copointed`](../../fp/core/copointed.h), return a `const A&` to a
value owned by the context. The [custom instance](../../test/src/core/copointed.cpp)
reads a field directly. Add [`WithCopointed`](../../fp/kernel/mixins/with_copointed.h)
to offer `fa.extract()` alongside `fp::extract(fa)`.

| Piece | Home | Verification |
| --- | --- | --- |
| Typeclass and default behaviour | [core](../../fp/core) | Test the public primitive and its laws with [`Id`](../type-system.md#id-as-the-reference-for-defaults). |
| Concrete type and instance | [data](../../fp/data) | Check type changes and each branch. |
| Constructor and method concepts | [kernel/traits](../../fp/kernel/traits) | Include positive and negative witnesses. |
| Primitive and derivative free operations | [kernel/ops](../../fp/kernel/ops) | Check argument order, partial application and returned types. |
| Optional methods | [kernel/mixins](../../fp/kernel/mixins) | Compare method and free call on the same input. |
| Laws | [laws](../../fp/laws) | Check each law and [agreement with related operations](../type-system.md#compatibility-laws) over generated inputs. |

Add headers to their group headers and register tests in
[test/CMakeLists.txt](../../test/CMakeLists.txt). Exercise the public
include from a separate program. Add `@sig` entries to the
[operation reference](../operations.md) and link working tests. The
[testing guide](testing.md) shows how to run properties and use `@fail`
for deliberately ill-formed calls.
