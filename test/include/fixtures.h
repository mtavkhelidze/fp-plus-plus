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

// Type constructors and payloads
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
struct StructWithPure : fp::kernel::mixins::WithPure<StructWithPure<A>> {};

template <typename A>
struct StructFunctor
    : fp::kernel::mixins::WithPure<StructFunctor<A>>
    , fp::kernel::mixins::WithFunctor<StructFunctor<A>> {};

template <typename A>
struct StructApplicative
    : fp::kernel::mixins::WithPure<StructApplicative<A>>
    , fp::kernel::mixins::WithFunctor<StructApplicative<A>>
    , fp::kernel::mixins::WithApply<StructApplicative<A>> {};

template <typename A>
struct StructMonad
    : fp::kernel::mixins::WithPure<StructMonad<A>>
    , fp::kernel::mixins::WithMonad<StructMonad<A>> {};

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
