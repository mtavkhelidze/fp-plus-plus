/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>
#include <string>

using namespace fp::data;
using namespace fp::kernel::ops;

TEST(Data_Either_Functor, maps_right_value_and_changes_type) {
    auto either = Either<String, int>::right(42);
    auto map = fmap([](int value) -> String { return std::to_string(value); });
    auto result = map(either);

    static_assert(std::same_as<decltype(result), Either<String, String>>);
    EXPECT_TRUE(result.is_right());
    EXPECT_EQ(
      result.fold(
        [](const String& error) -> String { return error; },
        [](const String& value) -> String { return value; }
      ),
      "42"
    );
}

TEST(Data_Either_Functor, preserves_left_value) {
    auto either = Either<String, int>::left("error");
    auto map = fmap([](int value) -> String { return std::to_string(value); });
    auto result = map(either);

    static_assert(std::same_as<decltype(result), Either<String, String>>);
    EXPECT_TRUE(result.is_left());
    EXPECT_EQ(
      result.fold(
        [](const String& error) -> String { return error; },
        [](const String& value) -> String { return value; }
      ),
      "error"
    );
}

TEST(Data_Either_Applicative, applies_right_function_to_right_value) {
    auto f = [](int value) -> String { return std::to_string(value); };
    auto ff = Either<String, decltype(f)>::right(f);
    auto fa = Either<String, int>::right(42);
    auto result = ap(ff)(fa);

    static_assert(std::same_as<decltype(result), Either<String, String>>);
    EXPECT_TRUE(result.is_right());
    EXPECT_EQ(
      result.fold(
        [](const String& error) -> String { return error; },
        [](const String& value) -> String { return value; }
      ),
      "42"
    );
}

TEST(Data_Either_Applicative, propagates_left_function) {
    auto f = [](int value) -> String { return std::to_string(value); };
    auto ff = Either<String, decltype(f)>::left("function error");
    auto fa = Either<String, int>::right(42);
    auto result = ap(ff)(fa);

    EXPECT_TRUE(result.is_left());
    EXPECT_EQ(
      result.fold(
        [](const String& error) -> String { return error; },
        [](const String& value) -> String { return value; }
      ),
      "function error"
    );
}

TEST(Data_Either_Applicative, propagates_left_value) {
    auto f = [](int value) -> String { return std::to_string(value); };
    auto ff = Either<String, decltype(f)>::right(f);
    auto fa = Either<String, int>::left("value error");
    auto result = ap(ff)(fa);

    EXPECT_TRUE(result.is_left());
    EXPECT_EQ(
      result.fold(
        [](const String& error) -> String { return error; },
        [](const String& value) -> String { return value; }
      ),
      "value error"
    );
}

static_assert(std::same_as<Left<int, Nothing>, Either<int, Nothing>>);
static_assert(std::same_as<Right<Nothing, String>, Either<Nothing, String>>);
static_assert(std::same_as<Left<int, String>, Either<int, String>>);
static_assert(std::same_as<Right<int, String>, Either<int, String>>);
static_assert(
  std::same_as<decltype(fp::kernel::ops::left(7)), Left<int, Nothing>>
);
static_assert(
  std::same_as<decltype(fp::kernel::ops::left(7)), Either<int, Nothing>>
);
static_assert(std::same_as<
              decltype(fp::kernel::ops::right("right")),
              Right<Nothing, String>>);
static_assert(std::same_as<
              decltype(fp::kernel::ops::right("right")),
              Either<Nothing, String>>);
static_assert(
  std::same_as<decltype(fp::kernel::ops::left<String>(7)), Left<int, String>>
);
static_assert(
  std::same_as<decltype(fp::kernel::ops::left<String>(7)), Either<int, String>>
);
static_assert(std::same_as<
              decltype(fp::kernel::ops::right<int>("right")),
              Right<int, String>>);
static_assert(std::same_as<
              decltype(fp::kernel::ops::right<int>("right")),
              Either<int, String>>);

TEST(Data_Either, left_factory_defaults_right_type_to_nothing) {
    auto either = fp::kernel::ops::left(10);
    static_assert(std::same_as<decltype(either), Left<int, Nothing>>);
    static_assert(std::same_as<decltype(either), Either<int, Nothing>>);

    EXPECT_TRUE(fp::kernel::ops::is_left(either));
    EXPECT_FALSE(fp::kernel::ops::is_right(either));
    EXPECT_EQ(
      either.fold(
        [](const int& value) -> int { return value; },
        [](const Nothing&) -> int { return -1; }
      ),
      10
    );
}

TEST(Data_Either, right_factory_defaults_left_type_to_nothing) {
    auto either = fp::kernel::ops::right("misha");
    static_assert(std::same_as<decltype(either), Right<Nothing, String>>);
    static_assert(std::same_as<decltype(either), Either<Nothing, String>>);

    EXPECT_FALSE(fp::kernel::ops::is_left(either));
    EXPECT_TRUE(fp::kernel::ops::is_right(either));
    EXPECT_EQ(
      either.fold(
        [](const Nothing&) -> String { return "unexpected left"; },
        [](const String& value) -> String { return value; }
      ),
      "misha"
    );
}

TEST(Data_Either, left_factory_constructs_left_either) {
    auto either = fp::kernel::ops::left<String>(7);

    EXPECT_TRUE(fp::kernel::ops::is_left(either));
    EXPECT_FALSE(fp::kernel::ops::is_right(either));
    EXPECT_EQ(
      either.fold(
        [](const int& value) -> String { return std::to_string(value); },
        [](const String& value) -> String { return value; }
      ),
      "7"
    );
}

TEST(Data_Either, right_factory_constructs_right_either) {
    auto either = fp::kernel::ops::right<int>("right value");

    EXPECT_FALSE(fp::kernel::ops::is_left(either));
    EXPECT_TRUE(fp::kernel::ops::is_right(either));
    EXPECT_EQ(
      either.fold(
        [](const int& value) -> String { return std::to_string(value); },
        [](const String& value) -> String { return value; }
      ),
      "right value"
    );
}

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
