/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>

// @cast void -> Nothing
// @cast const void -> Nothing
TEST(fp_cast, void_becomes_nothing) {
    static_assert(std::same_as<fp::cast<void>, fp::Nothing>);
    static_assert(std::same_as<fp::cast<const void>, fp::Nothing>);
}

// @cast Unit -> Unit
TEST(fp_cast, unit_preserves_its_type) {
    static_assert(std::same_as<fp::cast<decltype(fp::unit())>, fp::Unit>);
}

// @cast T -> T
// @cast T& -> T
// @cast const T& -> T
// @cast T&& -> T
TEST(fp_cast, scalars_drop_top_level_const_and_references) {
    static_assert(std::same_as<fp::cast<int>, int>);
    static_assert(std::same_as<fp::cast<const int>, int>);
    static_assert(std::same_as<fp::cast<int&>, int>);
    static_assert(std::same_as<fp::cast<const int&>, int>);
    static_assert(std::same_as<fp::cast<int&&>, int>);
    static_assert(std::same_as<fp::cast<const int&&>, int>);

    static_assert(std::same_as<fp::cast<double>, double>);
    static_assert(std::same_as<fp::cast<bool>, bool>);
    static_assert(std::same_as<fp::cast<char>, char>);
}

// @cast decltype(nullptr) -> Null
TEST(fp_cast, nullptr_deduces_null) {
    static_assert(std::same_as<fp::cast<decltype(nullptr)>, fp::Null>);
}
