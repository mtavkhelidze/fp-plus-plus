/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __TEST_INCLUDE_FP_TEST_H
#define __TEST_INCLUDE_FP_TEST_H
#pragma once

#ifndef FP_PLUS_PLUS_TESTING
#error "This file is for testing only. You most probably don't need it."
#endif  // FP_PLUS_PLUS_TESTING

#include <fp/fp.h>

#include <string>

namespace fp::test {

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
    , fp::kernel::mixins::WithApplicative<StructApplicative<A>> {};

template <typename A>
struct StructMonad
    : fp::kernel::mixins::WithPure<StructMonad<A>>
    , fp::kernel::mixins::WithFunctor<StructMonad<A>>
    , fp::kernel::mixins::WithApplicative<StructMonad<A>> {};
}  // namespace fp::test

namespace fp::test {

// int → String — format as price
constexpr auto formatPrice = [](const int& cents) -> String {
    return "$"
         + std::to_string(cents / 100)
         + "."
         + std::to_string(cents % 100);
};

// int → int — square the value
constexpr auto square = [](const int& x) -> int { return x * x; };

// int → int — triple the value
constexpr auto triple = [](const int& x) -> int { return x * 3; };

// int → double — halve the value
constexpr auto halve = [](const int& x) -> double { return (double)x / 2; };

// curry: int → (String → Tuple<int, String>) — tag a string with an id
constexpr auto withId = [](const int& id) -> auto {
    return [&](const auto& s) -> Tuple<int, fp::cast<decltype(s)>> {
        return Tuple{id, s};
    };
};
}  // namespace fp::test
#endif  // __TEST_INCLUDE_FP_TEST_H
