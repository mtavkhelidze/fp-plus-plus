/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

using namespace fp::data;
using namespace fp::internal::meta::product;

TEST(Internal_Meta_Product, distinguishes_tuples_from_pairs) {
    using Entry = const Tuple<int&, String>&;
    using Row = Pair<int, String>&&;
    static_assert(is_tuple<Entry> && !is_pair<Entry>);
    static_assert(is_pair<Row> && !is_tuple<Row>);
    static_assert(is_product<Entry>);
    static_assert(is_product<Row>);
    static_assert(is_product<Tuple<>>);
    static_assert(!is_product<Array<Unit, 2>>);
}

namespace {
// @sig: usesPairOverload :: IsProduct T => T -> Bool
template <IsProduct T>
constexpr auto usesPairOverload(const T&) -> bool {
    return false;
}

// @sig: usesPairOverload :: IsPair T => T -> Bool
template <IsPair T>
constexpr auto usesPairOverload(const T&) -> bool {
    return true;
}
}  // namespace

TEST(Internal_Meta_Product, prefers_the_specific_overload) {
    static_assert(usesPairOverload(Pair<Unit, Unit>{}));
    static_assert(!usesPairOverload(Tuple<Unit, Unit>{}));
}
