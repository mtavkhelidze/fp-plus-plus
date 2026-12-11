/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <string>

using fp::data::Either;
using fp::data::String;

TEST(Data_Either, folds_left_value) {
    auto either = Either<int, String>::left(7);
    int left_calls = 0;
    int right_calls = 0;

    const auto result = either.fold(
      [&left_calls](const int& value) -> String {
          ++left_calls;
          return "left: " + std::to_string(value);
      },
      [&right_calls](const String& value) -> String {
          ++right_calls;
          return value;
      }
    );

    EXPECT_TRUE(either.is_left());
    EXPECT_FALSE(either.is_right());
    EXPECT_EQ(result, "left: 7");
    EXPECT_EQ(left_calls, 1);
    EXPECT_EQ(right_calls, 0);
}

TEST(Data_Either, folds_right_value) {
    auto either = Either<int, String>::right("right value");
    int left_calls = 0;
    int right_calls = 0;

    const auto result = either.fold(
      [&left_calls](const int& value) -> String {
          ++left_calls;
          return std::to_string(value);
      },
      [&right_calls](const String& value) -> String {
          ++right_calls;
          return value;
      }
    );

    EXPECT_FALSE(either.is_left());
    EXPECT_TRUE(either.is_right());
    EXPECT_EQ(result, "right value");
    EXPECT_EQ(left_calls, 0);
    EXPECT_EQ(right_calls, 1);
}

TEST(Data_Either, distinguishes_equal_branch_types) {
    using SameTypes = Either<int, int>;
    auto left = SameTypes::left(9);
    auto right = SameTypes::right(9);

    const auto on_left = [](const int& value) -> String {
        return "left: " + std::to_string(value);
    };
    const auto on_right = [](const int& value) -> String {
        return "right: " + std::to_string(value);
    };

    EXPECT_TRUE(left.is_left());
    EXPECT_FALSE(left.is_right());
    EXPECT_EQ(left.fold(on_left, on_right), "left: 9");

    EXPECT_FALSE(right.is_left());
    EXPECT_TRUE(right.is_right());
    EXPECT_EQ(right.fold(on_left, on_right), "right: 9");
}

TEST(Data_Either, copy_shares_boxed_payload) {
    auto original = Either<int, String>::right("shared");
    auto copy = original;
    const String* original_payload = nullptr;
    const String* copied_payload = nullptr;

    const auto capture_payload =
      [](const Either<int, String>& either, const String*& payload) {
          either.fold(
            [](const int&) -> int { return 0; },
            [&payload](const String& value) -> int {
                payload = &value;
                return 0;
            }
          );
      };

    capture_payload(original, original_payload);
    capture_payload(copy, copied_payload);

    EXPECT_EQ(original_payload, copied_payload);
}
