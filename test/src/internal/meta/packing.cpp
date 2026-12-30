/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <initializer_list>
#include <memory>
#include <type_traits>

using namespace fp::data;
using namespace fp::internal::meta;

namespace {
struct MoveOnly {
    std::unique_ptr<Unit> value;
};

struct Immovable {
    Immovable(int /*value*/) {}
    Immovable(const Immovable&) = delete;
    Immovable(Immovable&&) = delete;
};
}  // namespace

TEST(Internal_Meta_Packing, a_c_string_becomes_an_fp_value) {
    static_assert(can_accept<const char*>);
    static_assert(std::is_same_v<cast<const char*>, String>);
    static_assert(!is_fp_value<const char*>);
    static_assert(is_fp_value<String>);
    static_assert(needs_packing<const char*>);
    static_assert(can_pack<const char*>);
}

TEST(Internal_Meta_Packing, fp_values_keep_their_declared_type) {
    static_assert(is_fp_value<int>);
    static_assert(!is_fp_value<const int>);
    static_assert(!is_fp_value<int&>);
    static_assert(!is_fp_value<Tuple<int&, const char*>>);
    static_assert(is_fp_value<Tuple<int, String>>);
    static_assert(!needs_packing<const String&>);
    static_assert(!needs_packing<Vector<int>&&>);
}

TEST(Internal_Meta_Packing, packing_a_move_only_row_requires_a_move) {
    using Row = Tuple<MoveOnly, const char*>;
    static_assert(can_accept<Row&>);
    static_assert(std::is_same_v<cast<Row&>, Tuple<MoveOnly, String>>);
    static_assert(needs_packing<Row&>);
    static_assert(!can_pack<Row&>);
    static_assert(can_pack<Row&&>);
    static_assert(!can_pack<const Row&&>);
}

TEST(Internal_Meta_Packing, checks_the_category_of_each_field) {
    static_assert(!can_pack<Pair<MoveOnly&, const char*>&&>);
    static_assert(can_pack<Pair<MoveOnly&&, const char*>&&>);
    static_assert(!can_pack<Pair<MoveOnly&&, const char*>&>);
}

TEST(Internal_Meta_Packing, converting_arrays_and_vectors_moves_rvalue_fields) {
    using Row = Pair<MoveOnly, const char*>;
    static_assert(!can_pack<Array<Row, 1>&>);
    static_assert(can_pack<Array<Row, 1>&&>);
    static_assert(!can_pack<Vector<Row>&>);
    static_assert(can_pack<Vector<Row>&&>);
}

TEST(Internal_Meta_Packing, follows_the_elements_a_collection_actually_reads) {
    static_assert(can_pack<MoveOnly[2]>);
    static_assert(!can_pack<MoveOnly(&)[2]>);
    static_assert(!can_pack<std::initializer_list<MoveOnly>>);
    static_assert(!can_pack<Vector<MoveOnly>&>);
    static_assert(!can_pack<const Vector<MoveOnly>&&>);
    static_assert(!can_pack<Tuple<Vector<MoveOnly>>&>);
    static_assert(can_pack<Vector<Immovable>&&>);
    static_assert(can_pack<Array<Immovable, 0>&>);
    static_assert(!can_pack<Array<int*, 0>&>);
}

TEST(Internal_Meta_Packing, unchanged_products_must_be_copyable_as_a_whole) {
    struct Value {
        Value(Value&);
    };
    static_assert(can_pack<Value&>);
    static_assert(!can_pack<Pair<Value, int>&>);
}

TEST(Internal_Meta_Packing, an_immovable_fp_value_cannot_be_packed) {
    static_assert(std::is_same_v<cast<Immovable>, Immovable>);
    static_assert(is_fp_value<Immovable>);
    static_assert(!can_pack<Immovable>);
}

TEST(Internal_Meta_Packing, rejected_types_stop_before_conversion) {
    static_assert(!can_pack<void>);
    static_assert(!is_fp_value<void>);
    static_assert(!needs_packing<int*>);
    static_assert(!can_pack<const std::nullptr_t&>);
    static_assert(!is_fp_value<Vector<Tuple<std::nullptr_t>>>);
}
