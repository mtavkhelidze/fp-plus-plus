/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

using namespace fp::data;
using fp::internal::string::IsCStr;

TEST(Internal_Meta_String, recognises_c_string_pointers_and_buffers) {
    static_assert(IsCStr<char*>);
    static_assert(IsCStr<char* const&>);
    static_assert(IsCStr<const char*>);
    static_assert(IsCStr<const char* const&>);
    static_assert(IsCStr<char (&)[3]>);
    static_assert(IsCStr<const char (&)[]>);
    static_assert(IsCStr<decltype("text")>);
    static_assert(!IsCStr<char[2][3]>);
    static_assert(!IsCStr<char**>);
    static_assert(!IsCStr<char* [2]>);
    static_assert(!IsCStr<Array<char, 3>>);
    static_assert(!IsCStr<String>);
}
