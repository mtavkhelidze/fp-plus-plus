/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

using namespace fp::data;
using fp::internal::meta::string::IsCStr;

TEST(Internal_Meta_String, recognises_character_pointers) {
    static_assert(IsCStr<char*>);
    static_assert(IsCStr<char* const&>);
    static_assert(IsCStr<const char*>);
    static_assert(IsCStr<const char* const&>);
}

TEST(Internal_Meta_String, recognises_character_arrays_and_literals) {
    static_assert(IsCStr<char (&)[3]>);
    static_assert(IsCStr<const char (&)[]>);
    static_assert(IsCStr<decltype("text")>);
}

TEST(Internal_Meta_String, rejects_non_c_strings) {
    static_assert(!IsCStr<char>);
    static_assert(!IsCStr<unsigned char*>);
    static_assert(!IsCStr<char[2][3]>);
    static_assert(!IsCStr<char**>);
    static_assert(!IsCStr<char* [2]>);
    static_assert(!IsCStr<Array<char, 3>>);
    static_assert(!IsCStr<String>);
}
