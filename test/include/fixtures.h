/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __TEST_INCLUDE_FIXTURES_H
#define __TEST_INCLUDE_FIXTURES_H
#pragma once

#ifndef FP_PLUS_PLUS_TESTING
#error "This header is for FP++ tests only."
#endif  // FP_PLUS_PLUS_TESTING

#include <fp/fp.h>

#include <memory>
#include <string>

namespace fp::test {

// Type constructors and values
template <typename... Args>
struct F {};

struct MoveOnly {
    std::unique_ptr<Unit> value;
};

struct Immovable {
    int value;

    Immovable(int x) : value(x) {}
    Immovable(const Immovable&) = delete;
    Immovable(Immovable&&) = delete;
};

// Contexts
template <typename A>
struct StructPointed : internal::storage::EnableStorage<StructPointed<A>> {
    // @sig: extract :: StructPointed<A> -> A
    static auto extract(const StructPointed& fa) -> const A& {
        return fa.get();
    }
};

template <typename A>
struct StructFunctor
    : internal::storage::EnableStorage<StructFunctor<A>>
    , kernel::mixins::WithFunctor<StructFunctor<A>> {
    // @sig: extract :: StructFunctor<A> -> A
    static auto extract(const StructFunctor& fa) -> const A& {
        return fa.get();
    }
};

template <typename A>
struct StructApplicative
    : internal::storage::EnableStorage<StructApplicative<A>>
    , kernel::mixins::WithFunctor<StructApplicative<A>>
    , kernel::mixins::WithApply<StructApplicative<A>> {
    // @sig: extract :: StructApplicative<A> -> A
    static auto extract(const StructApplicative& fa) -> const A& {
        return fa.get();
    }
};

template <typename A>
struct StructMonad
    : internal::storage::EnableStorage<StructMonad<A>>
    , kernel::mixins::WithMonad<StructMonad<A>> {
    // @sig: extract :: StructMonad<A> -> A
    static auto extract(const StructMonad& fa) -> const A& { return fa.get(); }
};

// Functions
// @sig: formatPrice :: int -> String
constexpr auto formatPrice = [](const int& cents) -> String {
    return "$"
         + std::to_string(cents / 100)
         + "."
         + std::to_string(cents % 100);
};

// @sig: square :: int -> int
constexpr auto square = [](const int& x) -> int { return x * x; };

// @sig: triple :: int -> int
constexpr auto triple = [](const int& x) -> int { return x * 3; };

// @sig: halve :: int -> double
constexpr auto halve = [](const int& x) -> double { return x / 2.0; };

// @sig: withId :: int -> A -> Tuple<int, cast<A>>
constexpr auto withId = [](int id) -> auto {
    return [id](const auto& s) -> Tuple<int, fp::cast<decltype(s)>> {
        return Tuple{id, s};
    };
};
}  // namespace fp::test
#endif  // __TEST_INCLUDE_FIXTURES_H
