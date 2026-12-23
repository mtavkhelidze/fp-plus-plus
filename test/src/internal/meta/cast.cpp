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

// @cast T * -> Ptr<T>
// @cast const T * -> Ptr<T>
// @cast T * const&& -> Ptr<T>
TEST(fp_cast, raw_pointers_provide_read_only_access) {
    static_assert(std::same_as<fp::cast<int*>, const int*>);
    static_assert(std::same_as<fp::cast<int*&>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<int* const&>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<int* const&&>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<const int*>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<const int* const&>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<fp::cast<int*>>, fp::Ptr<int>>);
}

// @cast void * -> Ptr<void>
TEST(fp_cast, void_pointers_become_read_only) {
    static_assert(std::same_as<fp::cast<void*>, const void*>);
    static_assert(std::same_as<fp::cast<const void*>, fp::Ptr<void>>);
}

// @cast T ** -> Ptr<T *>
TEST(fp_cast, nested_pointers_add_const_only_to_the_immediate_pointee) {
    static_assert(std::same_as<fp::cast<int**>, int* const*>);
    static_assert(std::same_as<fp::cast<int* const*>, fp::Ptr<int*>>);
    static_assert(std::same_as<fp::cast<const int**>, fp::Ptr<const int*>>);
    static_assert(std::same_as<fp::cast<int***>, int** const*>);
    static_assert(std::same_as<fp::cast<char**>, char* const*>);
    static_assert(std::same_as<fp::cast<fp::cast<int**>>, fp::cast<int**>>);
}

// --- Vector / Array ---

// @cast T *(*)[N] -> Ptr<T *[N]>
TEST(fp_cast, pointers_to_arrays_preserve_the_array_bound) {
    using Row = int* [2];
    using UnboundedRow = int*[];
    static_assert(std::same_as<fp::cast<Row*>, fp::Ptr<Row>>);
    static_assert(std::same_as<fp::cast<UnboundedRow*>, fp::Ptr<UnboundedRow>>);
}

// --- Strings ---

// @cast char * -> String
// @cast const char * -> String
TEST(fp_cast, character_pointers_become_strings) {
    static_assert(std::same_as<fp::cast<char*>, fp::String>);
    static_assert(std::same_as<fp::cast<char*&>, fp::String>);
    static_assert(std::same_as<fp::cast<char* const>, fp::String>);
    static_assert(std::same_as<fp::cast<char* const&>, fp::String>);
    static_assert(std::same_as<fp::cast<const char*>, fp::String>);
    static_assert(std::same_as<fp::cast<const char*&>, fp::String>);
    static_assert(std::same_as<fp::cast<const char* const&>, fp::String>);

    static_assert(std::same_as<fp::cast<fp::cast<char*>>, fp::String>);
    static_assert(std::same_as<fp::cast<fp::cast<const char*>>, fp::String>);
}

// @cast char[N] -> String
// @cast const char[N] -> String
// @cast const char[] -> String
TEST(fp_cast, character_arrays_and_literals_become_strings) {
    static_assert(std::same_as<fp::cast<char[3]>, fp::String>);
    static_assert(std::same_as<fp::cast<char (&)[3]>, fp::String>);
    static_assert(std::same_as<fp::cast<const char[3]>, fp::String>);
    static_assert(std::same_as<fp::cast<const char (&)[]>, fp::String>);
    static_assert(std::same_as<fp::cast<decltype("text")>, fp::String>);
}

// @cast String -> String
// @cast String&& -> String
TEST(fp_cast, strings_preserve_their_type) {
    static_assert(std::same_as<fp::cast<fp::String>, fp::String>);
    static_assert(std::same_as<fp::cast<const fp::String&>, fp::String>);
    static_assert(std::same_as<fp::cast<fp::String&&>, fp::String>);
}
