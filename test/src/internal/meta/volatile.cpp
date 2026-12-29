/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <initializer_list>

using namespace fp::data;
using fp::internal::meta::is_non_volatile;

TEST(Internal_Meta_Volatile, checks_the_referred_type) {
    static_assert(is_non_volatile<const Unit&>);
    static_assert(!is_non_volatile<volatile Unit>);
    static_assert(!is_non_volatile<const volatile Unit&>);
    static_assert(!is_non_volatile<volatile Unit&&>);
}

TEST(Internal_Meta_Volatile, checks_each_raw_pointer_and_its_pointee) {
    static_assert(is_non_volatile<const Unit* const&>);
    static_assert(!is_non_volatile<Unit* volatile&>);
    static_assert(!is_non_volatile<volatile Unit*>);
    static_assert(!is_non_volatile<Unit* volatile*>);
    static_assert(!is_non_volatile<volatile Unit**>);
}

TEST(Internal_Meta_Volatile, checks_arrays_and_initializer_lists) {
    static_assert(is_non_volatile<const Unit(&)[2]>);
    static_assert(!is_non_volatile<volatile Unit[2]>);
    static_assert(!is_non_volatile<Array<volatile Unit, 2>>);
    static_assert(!is_non_volatile<std::initializer_list<volatile Unit*>>);
    static_assert(!is_non_volatile<Array<volatile Unit*, 2>[3]>);
}

TEST(Internal_Meta_Volatile, checks_nested_product_fields) {
    static_assert(is_non_volatile<const Tuple<int&, String>&>);
    static_assert(!is_non_volatile<Tuple<volatile Unit&>>);
    static_assert(!is_non_volatile<const Vector<Pair<int, volatile Unit*>>&>);
}
