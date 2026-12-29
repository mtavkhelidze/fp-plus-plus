/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <functional>
#include <initializer_list>
#include <memory>
#include <string_view>
#include <type_traits>

namespace {
struct MoveOnly {
    std::unique_ptr<fp::Unit> value;
};
}  // namespace

// @cast cast<> -> Nothing
TEST(fp_cast, no_arguments_deduce_nothing) {
    static_assert(std::is_same_v<fp::cast<>, fp::Nothing>);
}

// @cast void -> Nothing
// @cast const void -> Nothing
TEST(fp_cast, void_becomes_nothing) {
    static_assert(std::is_same_v<fp::cast<void>, fp::Nothing>);
    static_assert(std::is_same_v<fp::cast<const void>, fp::Nothing>);
}

// @cast Unit -> Unit
TEST(fp_cast, unit_preserves_its_type) {
    static_assert(std::is_same_v<fp::cast<decltype(fp::unit())>, fp::Unit>);
}

// @cast T -> T
// @cast T& -> T
// @cast const T& -> T
// @cast T&& -> T
TEST(fp_cast, scalars_drop_top_level_const_and_references) {
    static_assert(std::is_same_v<fp::cast<int>, int>);
    static_assert(std::is_same_v<fp::cast<const int>, int>);
    static_assert(std::is_same_v<fp::cast<int&>, int>);
    static_assert(std::is_same_v<fp::cast<const int&>, int>);
    static_assert(std::is_same_v<fp::cast<int&&>, int>);
    static_assert(std::is_same_v<fp::cast<const int&&>, int>);

    static_assert(std::is_same_v<fp::cast<double>, double>);
    static_assert(std::is_same_v<fp::cast<bool>, bool>);
    static_assert(std::is_same_v<fp::cast<char>, char>);
}

// --- Vector / Array ---

// @cast T[N] -> Array<T, N>
// @cast const T[N] -> Array<T, N>
TEST(fp_cast, native_arrays_keep_their_length) {
    static_assert(std::is_same_v<fp::cast<int[3]>, fp::Array<int, 3>>);
    static_assert(std::is_same_v<fp::cast<int (&)[3]>, fp::Array<int, 3>>);
    static_assert(
      std::is_same_v<fp::cast<const int (&)[3]>, fp::Array<int, 3>>
    );
    static_assert(
      std::is_same_v<fp::cast<const double[2]>, fp::Array<double, 2>>
    );
}

// @cast Array<char, N> -> Array<char, N>
TEST(fp_cast, standard_arrays_keep_their_length_and_individual_characters) {
    using Letters = fp::Array<char, 3>;
    static_assert(std::is_same_v<fp::cast<const Letters&>, Letters>);
    static_assert(
      std::is_same_v<fp::cast<fp::Array<int, 0>>, fp::Array<int, 0>>
    );
    static_assert(
      std::is_same_v<fp::cast<fp::Array<const int, 2>>, fp::Array<int, 2>>
    );
}

// @cast Vector<Array<T, N>> -> Vector<Array<T, N>>
TEST(fp_cast, fixed_and_dynamic_dimensions_are_independent) {
    using FixedWidth = fp::Vector<fp::Array<int, 3>>;
    using FixedHeight = fp::Array<fp::Vector<int>, 2>;
    using Ragged = fp::Vector<fp::Vector<int>>;
    static_assert(std::is_same_v<fp::cast<const FixedWidth&>, FixedWidth>);
    static_assert(std::is_same_v<fp::cast<FixedHeight>, FixedHeight>);
    static_assert(std::is_same_v<fp::cast<Ragged>, Ragged>);
    static_assert(std::is_same_v<fp::cast<fp::cast<FixedWidth>>, FixedWidth>);
}

// @cast String[N] -> Array<String, N>
// @cast char *[N] -> Array<String, N>
// @cast const char *[N] -> Array<String, N>
// @cast Array<const char *, N> -> Array<String, N>
// @cast char[M][N] -> Array<String, M>
TEST(fp_cast, arrays_of_text_keep_one_string_per_element) {
    using Words = fp::Array<fp::String, 2>;
    static_assert(std::is_same_v<fp::cast<fp::String[2]>, Words>);
    static_assert(std::is_same_v<fp::cast<char* [2]>, Words>);
    static_assert(std::is_same_v<fp::cast<const char* [2]>, Words>);
    static_assert(std::is_same_v<fp::cast<fp::Array<const char*, 2>>, Words>);
    static_assert(std::is_same_v<fp::cast<char[2][3]>, Words>);
    static_assert(std::is_same_v<fp::cast<const char (&)[2][3]>, Words>);
}

TEST(fp_cast, arrays_normalise_each_tuple_element) {
    using Entry = fp::Tuple<const char*, int>;
    using Entries = fp::Array<fp::Tuple<fp::String, int>, 2>;
    static_assert(std::is_same_v<fp::cast<Entry[2]>, Entries>);
    static_assert(std::is_same_v<fp::cast<fp::Array<Entry, 2>>, Entries>);
}

// @cast T[M][N] -> Matrix<T, M, N>
// @cast const T[M][N] -> Matrix<T, M, N>
TEST(fp_cast, native_matrices_keep_rows_then_columns) {
    using Grid = fp::Matrix<int, 2, 3>;
    static_assert(std::is_same_v<fp::cast<int[2][3]>, Grid>);
    static_assert(std::is_same_v<fp::cast<const int (&)[2][3]>, Grid>);
    static_assert(std::is_same_v<fp::cast<int (&&)[2][3]>, Grid>);
    static_assert(
      std::is_same_v<fp::cast<const double[1][2]>, fp::Matrix<double, 1, 2>>
    );
    static_assert(std::is_same_v<fp::cast<fp::cast<int[2][3]>>, Grid>);
}

// @cast Array<Array<T, N>, M> -> Matrix<T, M, N>
// @cast Array<Array<const T, N>, M> -> Matrix<T, M, N>
// @cast Array<Array<char, N>, M> -> Matrix<char, M, N>
TEST(fp_cast, standard_array_rows_keep_both_dimensions) {
    using Grid = fp::Array<fp::Array<int, 3>, 2>;
    using ReadOnly = fp::Array<fp::Array<const int, 3>, 2>;
    using Letters = fp::Array<fp::Array<char, 3>, 2>;
    static_assert(std::is_same_v<fp::cast<const Grid&>, fp::Matrix<int, 2, 3>>);
    static_assert(std::is_same_v<fp::cast<ReadOnly>, fp::Matrix<int, 2, 3>>);
    static_assert(std::is_same_v<fp::cast<Letters>, fp::Matrix<char, 2, 3>>);
}

// @cast Array<T, N>[M] -> Matrix<T, M, N>
// @cast Array<T[N], M> -> Matrix<T, M, N>
TEST(fp_cast, mixed_native_and_standard_arrays_keep_both_dimensions) {
    using Grid = fp::Matrix<int, 2, 3>;
    static_assert(std::is_same_v<fp::cast<fp::Array<int, 3>[2]>, Grid>);
    static_assert(std::is_same_v<fp::cast<fp::Array<int[3], 2>>, Grid>);
    static_assert(
      std::is_same_v<fp::cast<fp::Array<int[3], 0>>, fp::Matrix<int, 0, 3>>
    );
    static_assert(
      std::is_same_v<fp::cast<fp::Array<int, 0>[2]>, fp::Matrix<int, 2, 0>>
    );
}

// @cast char *[M][N] -> Matrix<String, M, N>
// @cast const char *[M][N] -> Matrix<String, M, N>
// @cast char[M][N][K] -> Matrix<String, M, N>
TEST(fp_cast, matrices_of_text_keep_one_string_per_cell) {
    using Grid = fp::Matrix<fp::String, 2, 3>;
    static_assert(std::is_same_v<fp::cast<char* [2][3]>, Grid>);
    static_assert(std::is_same_v<fp::cast<const char* [2][3]>, Grid>);
    static_assert(std::is_same_v<fp::cast<char[2][3][4]>, Grid>);
    static_assert(
      std::is_same_v<fp::cast<fp::Matrix<const char*, 2, 3>>, Grid>
    );
}

TEST(fp_cast, matrices_of_move_only_elements_keep_both_dimensions) {
    using Grid = fp::Matrix<MoveOnly, 2, 3>;
    static_assert(std::is_same_v<fp::cast<MoveOnly[2][3]>, Grid>);
    static_assert(std::is_same_v<fp::cast<fp::Array<MoveOnly[3], 2>&&>, Grid>);
    static_assert(std::is_same_v<fp::cast<Grid&&>, Grid>);
}

// @cast T[M][N][K] -> Array<Matrix<T, N, K>, M>
// @cast Array<Array<Array<T, K>, N>, M> -> Array<Matrix<T, N, K>, M>
// @cast T[M][N][K][L] -> Array<Array<Matrix<T, K, L>, N>, M>
TEST(fp_cast, arrays_keep_dimensions_beyond_two) {
    using Cube = fp::Array<fp::Matrix<int, 3, 4>, 2>;
    static_assert(std::is_same_v<fp::cast<int[2][3][4]>, Cube>);
    static_assert(std::is_same_v<fp::cast<Cube>, Cube>);
    static_assert(
      std::is_same_v<fp::cast<int[1][2][3][4]>, fp::Array<Cube, 1>>
    );
    static_assert(std::is_same_v<
                  fp::cast<MoveOnly[1][1][1][1]>,
                  fp::Array<fp::Array<fp::Matrix<MoveOnly, 1, 1>, 1>, 1>>);
}

// --- Initializer lists ---

// @cast std::initializer_list<T> -> Vector<T>
TEST(fp_cast, initializer_lists_become_vectors) {
    using Numbers = std::initializer_list<int>;
    static_assert(std::is_same_v<fp::cast<Numbers>, fp::Vector<int>>);
    static_assert(std::is_same_v<fp::cast<const Numbers&>, fp::Vector<int>>);
    static_assert(std::is_same_v<fp::cast<Numbers&&>, fp::Vector<int>>);
    static_assert(std::is_same_v<fp::cast<fp::cast<Numbers>>, fp::Vector<int>>);
}

// @cast std::initializer_list<const char *> -> Vector<String>
TEST(fp_cast, initializer_lists_of_c_strings_become_vectors_of_strings) {
    using Words = fp::Vector<fp::String>;
    static_assert(
      std::is_same_v<fp::cast<std::initializer_list<const char*>>, Words>
    );
    static_assert(
      std::is_same_v<fp::cast<std::initializer_list<char*>>, Words>
    );
}

TEST(fp_cast, initializer_lists_normalise_each_tuple_element) {
    using Entries = std::initializer_list<fp::Tuple<const char*, int>>;
    using Packed = fp::Vector<fp::Tuple<fp::String, int>>;
    static_assert(std::is_same_v<fp::cast<const Entries&>, Packed>);
}

// @cast std::initializer_list<Array<T, N>> -> Vector<Array<T, N>>
TEST(fp_cast, initializer_lists_keep_fixed_row_widths) {
    using Row = fp::Array<int, 3>;
    static_assert(
      std::is_same_v<fp::cast<std::initializer_list<Row>>, fp::Vector<Row>>
    );
}

// @cast initializer_list<initializer_list<T>> -> Vector<Vector<T>>
TEST(fp_cast, nested_initializer_lists_become_nested_vectors) {
    using Rows = std::initializer_list<std::initializer_list<int>>;
    static_assert(std::is_same_v<fp::cast<Rows>, fp::Vector<fp::Vector<int>>>);
}

// --- Strings ---

// @cast char * -> String
// @cast const char * -> String
TEST(fp_cast, character_pointers_become_strings) {
    static_assert(std::is_same_v<fp::cast<char*>, fp::String>);
    static_assert(std::is_same_v<fp::cast<char*&>, fp::String>);
    static_assert(std::is_same_v<fp::cast<char* const>, fp::String>);
    static_assert(std::is_same_v<fp::cast<char* const&>, fp::String>);
    static_assert(std::is_same_v<fp::cast<const char*>, fp::String>);
    static_assert(std::is_same_v<fp::cast<const char*&>, fp::String>);
    static_assert(std::is_same_v<fp::cast<const char* const&>, fp::String>);

    static_assert(std::is_same_v<fp::cast<fp::cast<char*>>, fp::String>);
    static_assert(std::is_same_v<fp::cast<fp::cast<const char*>>, fp::String>);
}

// @cast char[N] -> String
// @cast const char[N] -> String
// @cast const char[] -> String
TEST(fp_cast, character_arrays_and_literals_become_strings) {
    static_assert(std::is_same_v<fp::cast<char[3]>, fp::String>);
    static_assert(std::is_same_v<fp::cast<char (&)[3]>, fp::String>);
    static_assert(std::is_same_v<fp::cast<const char[3]>, fp::String>);
    static_assert(std::is_same_v<fp::cast<const char (&)[]>, fp::String>);
    static_assert(std::is_same_v<fp::cast<decltype("text")>, fp::String>);
}

// @cast std::string_view -> String
TEST(fp_cast, string_views_become_owned_strings) {
    static_assert(std::is_same_v<fp::cast<std::string_view>, fp::String>);
    static_assert(
      std::is_same_v<fp::cast<const std::string_view&>, fp::String>
    );
}

// @cast String -> String
// @cast String&& -> String
TEST(fp_cast, strings_preserve_their_type) {
    static_assert(std::is_same_v<fp::cast<fp::String>, fp::String>);
    static_assert(std::is_same_v<fp::cast<const fp::String&>, fp::String>);
    static_assert(std::is_same_v<fp::cast<fp::String&&>, fp::String>);
}

// @cast R(Args...) -> R (*)(Args...)
TEST(fp_cast, functions_and_function_references_decay_to_pointers) {
    using fp::Unit;
    using Fn = Unit(Unit);
    using NoThrow = Unit(Unit) noexcept;

    static_assert(std::is_same_v<fp::cast<Fn>, Fn*>);
    static_assert(std::is_same_v<fp::cast<Fn&>, Fn*>);
    static_assert(std::is_same_v<fp::cast<NoThrow&>, NoThrow*>);
}

TEST(fp_cast, function_pointers_preserve_their_type) {
    using fp::Unit;
    using Fn = Unit (*)(Unit);
    using NoThrow = Unit (*)(Unit) noexcept;

    static_assert(std::is_same_v<fp::cast<Fn>, Fn>);
    static_assert(std::is_same_v<fp::cast<Fn&>, Fn>);
    static_assert(std::is_same_v<fp::cast<Fn const&>, Fn>);
    static_assert(std::is_same_v<fp::cast<NoThrow>, NoThrow>);
}

// @cast const U& -> std::decay_t<U>
TEST(fp_cast, ordinary_classes_preserve_their_type) {
    struct Value {};
    using Nested = fp::Vector<fp::Vector<Value>>;
    using Result = fp::Either<fp::Unit, Value>;
    static_assert(std::is_same_v<fp::cast<const Value&>, Value>);
    static_assert(std::is_same_v<fp::cast<Nested>, Nested>);
    static_assert(std::is_same_v<fp::cast<Result>, Result>);
}

TEST(fp_cast, move_only_values_have_the_same_type_in_both_categories) {
    static_assert(std::is_same_v<fp::cast<MoveOnly&>, MoveOnly>);
    static_assert(std::is_same_v<fp::cast<MoveOnly&&>, MoveOnly>);
}

// @cast Lambda& -> Lambda
TEST(fp_cast, callable_objects_preserve_their_type) {
    using Lambda = decltype([](int x) { return x; });
    static_assert(std::is_same_v<fp::cast<Lambda&>, Lambda>);
    static_assert(std::is_same_v<fp::cast<const std::plus<>&>, std::plus<>>);
}

// @cast std::function<R(Args...)> -> std::function<R(Args...)>
TEST(fp_cast, std_function_preserves_its_type) {
    using Fn = std::function<int(int)>;
    static_assert(std::is_same_v<fp::cast<const Fn&>, Fn>);
}

// @cast Tuple<Ts...> -> Tuple<cast<Ts>...>
TEST(fp_cast, tuples_normalise_references_and_text) {
    using Input = fp::Tuple<int&, const char*>;
    using Output = fp::Tuple<int, fp::String>;
    static_assert(std::is_same_v<fp::cast<fp::Tuple<>>, fp::Tuple<>>);
    static_assert(std::is_same_v<fp::cast<const Input&>, Output>);
    static_assert(std::is_same_v<fp::cast<Output>, Output>);
}

// @cast Pair<A, B> -> Pair<cast<A>, cast<B>>
// @cast Vector<T> -> Vector<cast<T>>
TEST(fp_cast, vectors_normalise_nested_pairs) {
    using Input = fp::Vector<fp::Pair<int, const char*>>;
    using Output = fp::Vector<fp::Pair<int, fp::String>>;
    static_assert(std::is_same_v<fp::cast<Input>, Output>);
    static_assert(std::is_same_v<fp::cast<Output>, Output>);
}
