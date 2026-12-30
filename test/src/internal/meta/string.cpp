/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string_view>

using namespace fp::data;
using fp::internal::meta::string::is_c_str;
using fp::internal::meta::string::is_str_view;

TEST(Internal_Meta_String, recognises_character_pointers) {
    static_assert(is_c_str<char*>);
    static_assert(is_c_str<char* const&>);
    static_assert(is_c_str<const char*>);
    static_assert(is_c_str<const char* const&>);
}

TEST(Internal_Meta_String, recognises_character_arrays_and_literals) {
    static_assert(is_c_str<char[3]>);
    static_assert(is_c_str<char (&)[3]>);
    static_assert(is_c_str<const char (&)[]>);
    static_assert(is_c_str<decltype("text")>);
    static_assert(!is_c_str<char[2][3]>);
    static_assert(!is_c_str<char* [2]>);
    static_assert(!is_c_str<Array<char, 3>>);
}

TEST(Internal_Meta_String, rejects_non_c_strings) {
    static_assert(!is_c_str<char>);
    static_assert(!is_c_str<unsigned char*>);
    static_assert(!is_c_str<char**>);
    static_assert(!is_c_str<String>);
}

TEST(Internal_Meta_String, distinguishes_string_views_from_c_strings) {
    static_assert(is_str_view<const std::string_view&>);
    static_assert(!is_c_str<std::string_view>);
    static_assert(!is_str_view<const char*>);
    static_assert(!is_str_view<String>);
}
