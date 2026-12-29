/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

using namespace fp::data;
using fp::internal::meta::string::is_c_str;

TEST(Internal_Meta_String, recognises_character_pointers) {
    static_assert(is_c_str<char*>);
    static_assert(is_c_str<char* const&>);
    static_assert(is_c_str<const char*>);
    static_assert(is_c_str<const char* const&>);
}

TEST(Internal_Meta_String, recognises_character_arrays_and_literals) {
    static_assert(is_c_str<char (&)[3]>);
    static_assert(is_c_str<const char (&)[]>);
    static_assert(is_c_str<decltype("text")>);
}

TEST(Internal_Meta_String, rejects_non_c_strings) {
    static_assert(!is_c_str<char>);
    static_assert(!is_c_str<unsigned char*>);
    static_assert(!is_c_str<char[2][3]>);
    static_assert(!is_c_str<char**>);
    static_assert(!is_c_str<char* [2]>);
    static_assert(!is_c_str<Array<char, 3>>);
    static_assert(!is_c_str<String>);
}
