/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

TEST(Kernel_Ctor_String, copies_a_buffer_without_a_terminator) {
    char buffer[3] = {'a', 'b', 'c'};
    auto text = fp::string(buffer);
    static_assert(std::is_same_v<decltype(text), fp::String>);
    buffer[0] = 'x';
    EXPECT_EQ(text, "abc");
}

TEST(Kernel_Ctor_String, stops_at_the_first_null) {
    const char buffer[] = "abc\0xyz";
    const char (&unbounded)[] = buffer;
    const char* pointer = buffer;
    EXPECT_EQ(fp::string(buffer), "abc");
    EXPECT_EQ(fp::string(unbounded), "abc");
    EXPECT_EQ(fp::string(pointer), "abc");
}

TEST(Kernel_Ctor_String, a_null_character_pointer_gives_an_empty_string) {
    const char* pointer = nullptr;
    EXPECT_TRUE(fp::string(pointer).empty());
}
