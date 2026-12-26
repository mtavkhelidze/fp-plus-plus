/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <concepts>
#include <functional>
#include <initializer_list>
#include <memory>

// @cast cast<> -> Nothing
TEST(fp_cast, no_arguments_deduce_nothing) {
    static_assert(std::same_as<fp::cast<>, fp::Nothing>);
}

// @cast void -> Nothing
// @cast const void -> Nothing
TEST(fp_cast, void_becomes_nothing) {
    static_assert(std::same_as<fp::cast<void>, fp::Nothing>);
    static_assert(std::same_as<fp::cast<const void>, fp::Nothing>);
}

// @cast Unit -> Unit
TEST(fp_cast, unit_preserves_its_type) {
    static_assert(std::same_as<fp::cast<decltype(fp::unit())>, fp::Unit>);
}

// @cast T -> T
// @cast T& -> T
// @cast const T& -> T
// @cast T&& -> T
TEST(fp_cast, scalars_drop_top_level_const_and_references) {
    static_assert(std::same_as<fp::cast<int>, int>);
    static_assert(std::same_as<fp::cast<const int>, int>);
    static_assert(std::same_as<fp::cast<int&>, int>);
    static_assert(std::same_as<fp::cast<const int&>, int>);
    static_assert(std::same_as<fp::cast<int&&>, int>);
    static_assert(std::same_as<fp::cast<const int&&>, int>);

    static_assert(std::same_as<fp::cast<double>, double>);
    static_assert(std::same_as<fp::cast<bool>, bool>);
    static_assert(std::same_as<fp::cast<char>, char>);
}

// @cast decltype(nullptr) -> Null
TEST(fp_cast, nullptr_deduces_null) {
    static_assert(std::same_as<fp::cast<decltype(nullptr)>, fp::Null>);
}

// @cast T * -> Ptr<T>
// @cast const T * -> Ptr<T>
// @cast T * const&& -> Ptr<T>
TEST(fp_cast, raw_pointers_provide_read_only_access) {
    static_assert(std::same_as<fp::cast<int*>, const int*>);
    static_assert(std::same_as<fp::cast<int*&>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<int* const&>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<int* const&&>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<const int*>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<const int* const&>, fp::Ptr<int>>);
    static_assert(std::same_as<fp::cast<fp::cast<int*>>, fp::Ptr<int>>);
}

// @cast void * -> Ptr<void>
TEST(fp_cast, void_pointers_become_read_only) {
    static_assert(std::same_as<fp::cast<void*>, const void*>);
    static_assert(std::same_as<fp::cast<const void*>, fp::Ptr<void>>);
}

// @cast T ** -> Ptr<T *>
TEST(fp_cast, nested_pointers_add_const_only_to_the_immediate_pointee) {
    static_assert(std::same_as<fp::cast<int**>, int* const*>);
    static_assert(std::same_as<fp::cast<int* const*>, fp::Ptr<int*>>);
    static_assert(std::same_as<fp::cast<const int**>, fp::Ptr<const int*>>);
    static_assert(std::same_as<fp::cast<int***>, int** const*>);
    static_assert(std::same_as<fp::cast<char**>, char* const*>);
    static_assert(std::same_as<fp::cast<fp::cast<int**>>, fp::cast<int**>>);
}

// --- Vector / Array ---

// @cast T[N] -> Array<T, N>
// @cast const T[N] -> Array<T, N>
TEST(fp_cast, native_arrays_keep_their_length) {
    static_assert(std::same_as<fp::cast<int[3]>, fp::Array<int, 3>>);
    static_assert(std::same_as<fp::cast<int (&)[3]>, fp::Array<int, 3>>);
    static_assert(std::same_as<fp::cast<const int (&)[3]>, fp::Array<int, 3>>);
    static_assert(
      std::same_as<fp::cast<const double[2]>, fp::Array<double, 2>>
    );
    static_assert(std::same_as<fp::cast<int* [2]>, fp::Array<fp::Ptr<int>, 2>>);
}

// @cast Array<char, N> -> Array<char, N>
TEST(fp_cast, standard_arrays_keep_their_length_and_individual_characters) {
    using Letters = fp::Array<char, 3>;
    static_assert(std::same_as<fp::cast<const Letters&>, Letters>);
    static_assert(std::same_as<fp::cast<fp::Array<int, 0>>, fp::Array<int, 0>>);
    static_assert(
      std::same_as<fp::cast<fp::Array<const int, 2>>, fp::Array<int, 2>>
    );
}

// @cast Vector<Array<T, N>> -> Vector<Array<T, N>>
TEST(fp_cast, fixed_and_dynamic_dimensions_are_independent) {
    using FixedWidth = fp::Vector<fp::Array<int, 3>>;
    using FixedHeight = fp::Array<fp::Vector<int>, 2>;
    using Ragged = fp::Vector<fp::Vector<int>>;
    static_assert(std::same_as<fp::cast<const FixedWidth&>, FixedWidth>);
    static_assert(std::same_as<fp::cast<FixedHeight>, FixedHeight>);
    static_assert(std::same_as<fp::cast<Ragged>, Ragged>);
    static_assert(std::same_as<fp::cast<fp::cast<FixedWidth>>, FixedWidth>);
}

// @cast String[N] -> Array<String, N>
// @cast char *[N] -> Array<String, N>
// @cast const char *[N] -> Array<String, N>
// @cast Array<const char *, N> -> Array<String, N>
// @cast char[M][N] -> Array<String, M>
TEST(fp_cast, arrays_of_text_keep_one_string_per_element) {
    using Words = fp::Array<fp::String, 2>;
    static_assert(std::same_as<fp::cast<fp::String[2]>, Words>);
    static_assert(std::same_as<fp::cast<char* [2]>, Words>);
    static_assert(std::same_as<fp::cast<const char* [2]>, Words>);
    static_assert(std::same_as<fp::cast<fp::Array<const char*, 2>>, Words>);
    static_assert(std::same_as<fp::cast<char[2][3]>, Words>);
    static_assert(std::same_as<fp::cast<const char (&)[2][3]>, Words>);
}

// @cast Array<std::shared_ptr<T>, N> -> Array<std::shared_ptr<T>, N>
// @cast Array<std::unique_ptr<T>, N>&& -> Array<std::unique_ptr<T>, N>
TEST(fp_cast, arrays_of_smart_pointers_keep_the_pointer_type) {
    using Shared = fp::Array<std::shared_ptr<const int>, 2>;
    using Unique = fp::Array<std::unique_ptr<int>, 2>;
    static_assert(std::same_as<fp::cast<const Shared&>, Shared>);
    static_assert(std::same_as<fp::cast<Unique&&>, Unique>);
}

// @cast Tuple<Ts...>[N] -> Array<Tuple<Ts...>, N>
// @cast Array<Tuple<Ts...>, N> -> Array<Tuple<Ts...>, N>
TEST(fp_cast, arrays_preserve_tuple_elements) {
    using Entry = fp::Tuple<const char*, int>;
    using Entries = fp::Array<Entry, 2>;
    static_assert(std::same_as<fp::cast<Entry[2]>, Entries>);
    static_assert(std::same_as<fp::cast<fp::Array<Entry, 2>>, Entries>);
}

// @cast T[M][N] -> Matrix<T, M, N>
// @cast const T[M][N] -> Matrix<T, M, N>
TEST(fp_cast, native_matrices_keep_rows_then_columns) {
    using Grid = fp::Matrix<int, 2, 3>;
    static_assert(std::same_as<fp::cast<int[2][3]>, Grid>);
    static_assert(std::same_as<fp::cast<const int (&)[2][3]>, Grid>);
    static_assert(std::same_as<fp::cast<int (&&)[2][3]>, Grid>);
    static_assert(
      std::same_as<fp::cast<const double[1][2]>, fp::Matrix<double, 1, 2>>
    );
    static_assert(std::same_as<fp::cast<fp::cast<int[2][3]>>, Grid>);
}

// @cast Array<Array<T, N>, M> -> Matrix<T, M, N>
// @cast Array<Array<const T, N>, M> -> Matrix<T, M, N>
// @cast Array<Array<char, N>, M> -> Matrix<char, M, N>
TEST(fp_cast, standard_array_rows_keep_both_dimensions) {
    using Grid = fp::Array<fp::Array<int, 3>, 2>;
    using ReadOnly = fp::Array<fp::Array<const int, 3>, 2>;
    using Letters = fp::Array<fp::Array<char, 3>, 2>;
    static_assert(std::same_as<fp::cast<const Grid&>, fp::Matrix<int, 2, 3>>);
    static_assert(std::same_as<fp::cast<ReadOnly>, fp::Matrix<int, 2, 3>>);
    static_assert(std::same_as<fp::cast<Letters>, fp::Matrix<char, 2, 3>>);
}

// @cast Array<T, N>[M] -> Matrix<T, M, N>
// @cast Array<T[N], M> -> Matrix<T, M, N>
TEST(fp_cast, mixed_native_and_standard_arrays_keep_both_dimensions) {
    using Grid = fp::Matrix<int, 2, 3>;
    static_assert(std::same_as<fp::cast<fp::Array<int, 3>[2]>, Grid>);
    static_assert(std::same_as<fp::cast<fp::Array<int[3], 2>>, Grid>);
    static_assert(
      std::same_as<fp::cast<fp::Array<int[3], 0>>, fp::Matrix<int, 0, 3>>
    );
    static_assert(
      std::same_as<fp::cast<fp::Array<int, 0>[2]>, fp::Matrix<int, 2, 0>>
    );
}

// @cast char *[M][N] -> Matrix<String, M, N>
// @cast const char *[M][N] -> Matrix<String, M, N>
// @cast char[M][N][K] -> Matrix<String, M, N>
TEST(fp_cast, matrices_of_text_keep_one_string_per_cell) {
    using Grid = fp::Matrix<fp::String, 2, 3>;
    static_assert(std::same_as<fp::cast<char* [2][3]>, Grid>);
    static_assert(std::same_as<fp::cast<const char* [2][3]>, Grid>);
    static_assert(std::same_as<fp::cast<char[2][3][4]>, Grid>);
    static_assert(std::same_as<fp::cast<fp::Matrix<const char*, 2, 3>>, Grid>);
}

// @cast std::unique_ptr<T>[M][N] -> Matrix<std::unique_ptr<T>, M, N>
TEST(fp_cast, matrices_of_move_only_elements_keep_both_dimensions) {
    using Unique = std::unique_ptr<int>;
    using Grid = fp::Matrix<Unique, 2, 3>;
    static_assert(std::same_as<fp::cast<Unique[2][3]>, Grid>);
    static_assert(std::same_as<fp::cast<fp::Array<Unique[3], 2>&&>, Grid>);
    static_assert(std::same_as<fp::cast<Grid&&>, Grid>);
}

// @cast T[M][N][K] -> Array<Matrix<T, N, K>, M>
// @cast Array<Array<Array<T, K>, N>, M> -> Array<Matrix<T, N, K>, M>
// @cast T[M][N][K][L] -> Array<Array<Matrix<T, K, L>, N>, M>
// @cast Unique[M][N][K][L] -> Array<Array<Matrix<Unique, K, L>, N>, M>
TEST(fp_cast, arrays_keep_dimensions_beyond_two) {
    using Cube = fp::Array<fp::Matrix<int, 3, 4>, 2>;
    using Unique = std::unique_ptr<int>;
    static_assert(std::same_as<fp::cast<int[2][3][4]>, Cube>);
    static_assert(std::same_as<fp::cast<Cube>, Cube>);
    static_assert(std::same_as<fp::cast<int[1][2][3][4]>, fp::Array<Cube, 1>>);
    static_assert(std::same_as<
                  fp::cast<Unique[1][1][1][1]>,
                  fp::Array<fp::Array<fp::Matrix<Unique, 1, 1>, 1>, 1>>);
}

// @cast T *(*)[N] -> Ptr<T *[N]>
TEST(fp_cast, pointers_to_arrays_preserve_the_array_bound) {
    using Row = int* [2];
    using UnboundedRow = int*[];
    static_assert(std::same_as<fp::cast<Row*>, fp::Ptr<Row>>);
    static_assert(std::same_as<fp::cast<UnboundedRow*>, fp::Ptr<UnboundedRow>>);
}

// --- Initializer lists ---

// @cast std::initializer_list<T> -> Vector<T>
TEST(fp_cast, initializer_lists_become_vectors) {
    using Numbers = std::initializer_list<int>;
    static_assert(std::same_as<fp::cast<Numbers>, fp::Vector<int>>);
    static_assert(std::same_as<fp::cast<const Numbers&>, fp::Vector<int>>);
    static_assert(std::same_as<fp::cast<Numbers&&>, fp::Vector<int>>);
    static_assert(std::same_as<fp::cast<fp::cast<Numbers>>, fp::Vector<int>>);
}

// @cast std::initializer_list<const char *> -> Vector<String>
TEST(fp_cast, initializer_lists_of_c_strings_become_vectors_of_strings) {
    using Words = fp::Vector<fp::String>;
    static_assert(
      std::same_as<fp::cast<std::initializer_list<const char*>>, Words>
    );
    static_assert(std::same_as<fp::cast<std::initializer_list<char*>>, Words>);
}

// @cast std::initializer_list<Tuple<Ts...>> -> Vector<Tuple<Ts...>>
TEST(fp_cast, initializer_lists_preserve_tuple_elements) {
    using Entry = fp::Tuple<const char*, int>;
    using Entries = std::initializer_list<Entry>;
    static_assert(std::same_as<fp::cast<const Entries&>, fp::Vector<Entry>>);
}

// @cast std::initializer_list<Array<T, N>> -> Vector<Array<T, N>>
TEST(fp_cast, initializer_lists_keep_fixed_row_widths) {
    using Row = fp::Array<int, 3>;
    static_assert(
      std::same_as<fp::cast<std::initializer_list<Row>>, fp::Vector<Row>>
    );
}

// @cast std::initializer_list<std::initializer_list<T>> -> Vector<Vector<T>>
TEST(fp_cast, nested_initializer_lists_become_nested_vectors) {
    using Rows = std::initializer_list<std::initializer_list<int>>;
    static_assert(std::same_as<fp::cast<Rows>, fp::Vector<fp::Vector<int>>>);
}

// --- Strings ---

// @cast char * -> String
// @cast const char * -> String
TEST(fp_cast, character_pointers_become_strings) {
    static_assert(std::same_as<fp::cast<char*>, fp::String>);
    static_assert(std::same_as<fp::cast<char*&>, fp::String>);
    static_assert(std::same_as<fp::cast<char* const>, fp::String>);
    static_assert(std::same_as<fp::cast<char* const&>, fp::String>);
    static_assert(std::same_as<fp::cast<const char*>, fp::String>);
    static_assert(std::same_as<fp::cast<const char*&>, fp::String>);
    static_assert(std::same_as<fp::cast<const char* const&>, fp::String>);

    static_assert(std::same_as<fp::cast<fp::cast<char*>>, fp::String>);
    static_assert(std::same_as<fp::cast<fp::cast<const char*>>, fp::String>);
}

// @cast char[N] -> String
// @cast const char[N] -> String
// @cast const char[] -> String
TEST(fp_cast, character_arrays_and_literals_become_strings) {
    static_assert(std::same_as<fp::cast<char[3]>, fp::String>);
    static_assert(std::same_as<fp::cast<char (&)[3]>, fp::String>);
    static_assert(std::same_as<fp::cast<const char[3]>, fp::String>);
    static_assert(std::same_as<fp::cast<const char (&)[]>, fp::String>);
    static_assert(std::same_as<fp::cast<decltype("text")>, fp::String>);
}

// @cast String -> String
// @cast String&& -> String
TEST(fp_cast, strings_preserve_their_type) {
    static_assert(std::same_as<fp::cast<fp::String>, fp::String>);
    static_assert(std::same_as<fp::cast<const fp::String&>, fp::String>);
    static_assert(std::same_as<fp::cast<fp::String&&>, fp::String>);
}

// @cast R(Args...) -> R (*)(Args...)
TEST(fp_cast, functions_and_function_references_decay_to_pointers) {
    using fp::Unit;
    using Fn = Unit(Unit);
    using NoThrow = Unit(Unit) noexcept;

    static_assert(std::same_as<fp::cast<Fn>, Fn*>);
    static_assert(std::same_as<fp::cast<Fn&>, Fn*>);
    static_assert(std::same_as<fp::cast<NoThrow&>, NoThrow*>);
}

TEST(fp_cast, function_pointers_preserve_their_type) {
    using fp::Unit;
    using Fn = Unit (*)(Unit);
    using NoThrow = Unit (*)(Unit) noexcept;

    static_assert(std::same_as<fp::cast<Fn>, Fn>);
    static_assert(std::same_as<fp::cast<Fn&>, Fn>);
    static_assert(std::same_as<fp::cast<Fn const&>, Fn>);
    static_assert(std::same_as<fp::cast<NoThrow>, NoThrow>);
}

// @cast const U& -> std::decay_t<U>
TEST(fp_cast, ordinary_classes_preserve_their_type) {
    struct Value {};
    struct MoveOnly {
        std::unique_ptr<fp::Unit> value;
    };
    using Nested = fp::Vector<fp::Vector<Value>>;
    using Result = fp::Either<fp::Unit, Value>;
    static_assert(std::same_as<fp::cast<const Value&>, Value>);
    static_assert(std::same_as<fp::cast<MoveOnly&&>, MoveOnly>);
    static_assert(std::same_as<fp::cast<Nested>, Nested>);
    static_assert(std::same_as<fp::cast<Result>, Result>);
}

// @cast Lambda& -> Lambda
TEST(fp_cast, callable_objects_preserve_their_type) {
    using Lambda = decltype([](int x) { return x; });
    static_assert(std::same_as<fp::cast<Lambda&>, Lambda>);
    static_assert(std::same_as<fp::cast<const std::plus<>&>, std::plus<>>);
}

// @cast std::function<R(Args...)> -> std::function<R(Args...)>
TEST(fp_cast, std_function_preserves_its_type) {
    using Fn = std::function<int(int)>;
    static_assert(std::same_as<fp::cast<const Fn&>, Fn>);
}

// @cast Shared<A> -> Shared<A>
TEST(fp_cast, shared_pointers_preserve_their_type) {
    using fp::Shared;
    using fp::Unit;

    static_assert(std::same_as<fp::cast<Shared<Unit>>, Shared<Unit>>);
    static_assert(
      std::same_as<fp::cast<Shared<const Unit>&>, Shared<const Unit>>
    );
    static_assert(
      std::same_as<fp::cast<Shared<const char*>>, Shared<const char*>>
    );
}

// @cast Unique<A>&& -> Unique<A>
TEST(fp_cast, unique_pointers_preserve_their_type) {
    using fp::Unique;
    using fp::Unit;

    static_assert(std::same_as<fp::cast<Unique<Unit>&&>, Unique<Unit>>);
    static_assert(
      std::same_as<fp::cast<Unique<const char*>&&>, Unique<const char*>>
    );
}

// @cast Tuple<Ts...> -> Tuple<Ts...>
TEST(fp_cast, tuples_preserve_their_element_types) {
    using fp::Tuple;
    using Text = Tuple<const char*>;
    using Nested = Tuple<fp::Unique<fp::Unit>, Text>;

    static_assert(std::same_as<fp::cast<Tuple<>>, Tuple<>>);
    static_assert(std::same_as<fp::cast<const Text&>, Text>);
    static_assert(std::same_as<fp::cast<Nested&&>, Nested>);
}
