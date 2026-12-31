/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <type_traits>
#include <utility>

using namespace fp::data;
using namespace fp::kernel::ops;

TEST(Data_Either, both_branches_pack_text_before_storage) {
    using Text = Either<String, String>;
    char word[] = {'o', 'k'};
    auto l = Text::left(word);
    auto r = Text::right(word);
    word[0] = 'X';

    auto read = [](const String& s) { return s; };
    EXPECT_EQ(l.fold(read, read), "ok");
    EXPECT_EQ(r.fold(read, read), "ok");
}

TEST(Data_Either, right_packs_native_arrays) {
    int xs[] = {1, 2};
    auto result = right<String>(xs);
    using Row = Array<int, 2>;
    static_assert(std::is_same_v<decltype(result), Either<String, Row>>);
    xs[0] = 0;
    EXPECT_EQ(
      result.fold(
        [](const String&) { return 0; }, [](const Row& row) { return row[0]; }
      ),
      1
    );
}

TEST(Data_Either, right_moves_a_callable_into_storage) {
    auto answer = [x = std::make_unique<int>(42)] { return *x; };
    constexpr auto acceptsLeft = []<typename T>(T& x) {
        return requires { left<String>(x); };
    };
    constexpr auto acceptsRight = []<typename T>(T& x) {
        return requires { right<String>(x); };
    };
    static_assert(!acceptsLeft(answer));
    static_assert(!acceptsRight(answer));

    auto result = right<String>(std::move(answer));
    static_assert(
      std::is_same_v<decltype(result), Either<String, decltype(answer)>>
    );
    auto onError = [](const String&) { return 0; };
    auto call = [](const auto& f) { return f(); };
    EXPECT_EQ(result.fold(onError, call), 42);
}

TEST(Data_Either, factories_check_the_input_before_implicit_conversion) {
    using Result = Either<int, String>;
    constexpr auto acceptsLeft = []<typename T>(T&& x) {
        return requires { Result::left(x); };
    };
    constexpr auto acceptsRight = []<typename T>(T&& x) {
        return requires { Result::right(x); };
    };

    volatile short number = 42;
    const char* volatile text = "hello";
    static_assert(!acceptsLeft(number));
    static_assert(!acceptsRight(text));
}

TEST(Data_Either_Functor, identity_and_composition_preserve_the_branch) {
    using Result = Either<int, int>;
    auto observe = [](const Result& result) {
        return Pair{result.is_right(), result.fold(identity, identity)};
    };
    auto inc = [](int x) { return x + 1; };
    auto twice = [](int x) { return x * 2; };

    for (const auto& fa : {Result::left(20), Result::right(20)}) {
        EXPECT_EQ(observe(fmap(identity)(fa)), observe(fa));
        auto steps = fmap(twice)(fmap(inc)(fa));
        auto combined = fmap(pipe(inc, twice))(fa);
        EXPECT_EQ(observe(steps), observe(combined));
    }
}

TEST(Data_Either_Functor, maps_right_value_and_changes_type) {
    auto either = Either<String, int>::right(42);
    auto map = fmap([](int value) -> String { return std::to_string(value); });
    auto result = map(either);

    static_assert(std::is_same_v<decltype(result), Either<String, String>>);
    EXPECT_TRUE(result.is_right());
    EXPECT_EQ(
      result.fold(
        [](const String& error) -> String { return error; },
        [](const String& value) -> String { return value; }
      ),
      "42"
    );
}

TEST(Data_Either_Functor, packs_right_and_skips_the_function_on_left) {
    int calls = 0;
    auto label = fmap([&calls](int x) {
        ++calls;
        return x > 0 ? "positive" : "nonpositive";
    });
    auto either = Either<String, int>::left("error");
    auto result = label(either);

    static_assert(std::is_same_v<decltype(result), Either<String, String>>);
    EXPECT_EQ(calls, 0);
    EXPECT_TRUE(result.is_left());
    auto read = [](const String& s) { return s; };
    EXPECT_EQ(result.fold(read, read), "error");

    auto success = label(right<String>(42));
    EXPECT_EQ(calls, 1);
    EXPECT_TRUE(success.is_right());
    EXPECT_EQ(success.fold(read, read), "positive");
}

TEST(Data_Either_Apply, applies_right_function_to_right_value) {
    static_assert(fp::kernel::traits::is_apply<Either>);
    static_assert(!fp::kernel::traits::is_applicative<Either>);
    auto f = [](int value) -> String { return std::to_string(value); };
    auto ff = Either<String, decltype(f)>::right(f);
    auto fa = Either<String, int>::right(42);
    auto result = ap(ff)(fa);

    static_assert(std::is_same_v<decltype(result), Either<String, String>>);
    EXPECT_TRUE(result.is_right());
    EXPECT_EQ(
      result.fold(
        [](const String& error) -> String { return error; },
        [](const String& value) -> String { return value; }
      ),
      "42"
    );
}

TEST(Data_Either_Apply, propagates_left_function) {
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

TEST(Data_Either_Apply, propagates_left_value) {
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

static_assert(std::is_same_v<Left<int, Nothing>, Either<int, Nothing>>);
static_assert(std::is_same_v<Right<Nothing, String>, Either<Nothing, String>>);
static_assert(std::is_same_v<Left<int, String>, Either<int, String>>);
static_assert(std::is_same_v<Right<int, String>, Either<int, String>>);
static_assert(std::is_same_v<decltype(left(7)), Left<int, Nothing>>);
static_assert(std::is_same_v<decltype(left(7)), Either<int, Nothing>>);
static_assert(std::is_same_v<decltype(right("right")), Right<Nothing, String>>);
static_assert(
  std::is_same_v<decltype(right("right")), Either<Nothing, String>>
);
static_assert(std::is_same_v<decltype(left<String>(7)), Left<int, String>>);
static_assert(std::is_same_v<decltype(left<String>(7)), Either<int, String>>);
static_assert(
  std::is_same_v<decltype(right<int>("right")), Right<int, String>>
);
static_assert(
  std::is_same_v<decltype(right<int>("right")), Either<int, String>>
);

TEST(Data_Either, left_factory_defaults_right_type_to_nothing) {
    auto either = left(10);
    static_assert(std::is_same_v<decltype(either), Left<int, Nothing>>);
    static_assert(std::is_same_v<decltype(either), Either<int, Nothing>>);

    EXPECT_TRUE(is_left(either));
    EXPECT_FALSE(is_right(either));
    EXPECT_EQ(
      either.fold(
        [](const int& value) -> int { return value; },
        [](const Nothing&) -> int { return -1; }
      ),
      10
    );
}

TEST(Data_Either, right_factory_defaults_left_type_to_nothing) {
    auto either = right("misha");
    static_assert(std::is_same_v<decltype(either), Right<Nothing, String>>);
    static_assert(std::is_same_v<decltype(either), Either<Nothing, String>>);

    EXPECT_FALSE(is_left(either));
    EXPECT_TRUE(is_right(either));
    EXPECT_EQ(
      either.fold(
        [](const Nothing&) -> String { return "unexpected left"; },
        [](const String& value) -> String { return value; }
      ),
      "misha"
    );
}

TEST(Data_Either, left_factory_constructs_left_either) {
    auto either = left<String>(7);

    EXPECT_TRUE(is_left(either));
    EXPECT_FALSE(is_right(either));
    EXPECT_EQ(
      either.fold(
        [](const int& value) -> String { return std::to_string(value); },
        [](const String& value) -> String { return value; }
      ),
      "7"
    );
}

TEST(Data_Either, right_factory_constructs_right_either) {
    auto either = right<int>("right value");

    EXPECT_FALSE(is_left(either));
    EXPECT_TRUE(is_right(either));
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

TEST(Data_Either, fold_invokes_temporary_arrows_as_const_lvalues) {
    struct Read {
        auto operator()(int x) const& -> int { return x; }
        auto operator()(int) && -> int = delete;
    };

    EXPECT_EQ(left<int>(7).fold(Read{}, Read{}), 7);
    EXPECT_EQ(right<int>(42).fold(Read{}, Read{}), 42);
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

TEST(Data_Either, copy_shares_boxed_value) {
    auto original = Either<int, String>::right("shared");
    auto copy = original;
    const String* original_addr = nullptr;
    const String* copy_addr = nullptr;

    const auto capture_addr =
      [](const Either<int, String>& either, const String*& addr) {
          either.fold(
            [](const int&) -> int { return 0; },
            [&addr](const String& value) -> int {
                addr = &value;
                return 0;
            }
          );
      };

    capture_addr(original, original_addr);
    capture_addr(copy, copy_addr);

    EXPECT_EQ(original_addr, copy_addr);
}
