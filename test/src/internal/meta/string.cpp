/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

using namespace fp::data;
using fp::internal::string::is_c_str;

TEST(Internal_Meta_String, recognises_c_string_pointers_and_buffers) {
    static_assert(is_c_str<char*>);
    static_assert(is_c_str<char* const&>);
    static_assert(is_c_str<const char*>);
    static_assert(is_c_str<const char* const&>);
    static_assert(is_c_str<char (&)[3]>);
    static_assert(is_c_str<const char (&)[]>);
    static_assert(is_c_str<decltype("text")>);
    static_assert(!is_c_str<char[2][3]>);
    static_assert(!is_c_str<char**>);
    static_assert(!is_c_str<char* [2]>);
    static_assert(!is_c_str<Array<char, 3>>);
    static_assert(!is_c_str<String>);
}
