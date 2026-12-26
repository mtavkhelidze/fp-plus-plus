/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <initializer_list>

using namespace fp::data;
using fp::internal::meta::is_non_volatile;
using fp::internal::meta::NonVolatile;

TEST(Internal_Meta_Volatile, checks_the_referred_type) {
    static_assert(is_non_volatile<const Unit&>);
    static_assert(!is_non_volatile<volatile Unit>);
    static_assert(!NonVolatile<const volatile Unit&>);
    static_assert(!NonVolatile<volatile Unit&&>);
}

TEST(Internal_Meta_Volatile, checks_each_raw_pointer_and_its_pointee) {
    static_assert(NonVolatile<const Unit* const&>);
    static_assert(!NonVolatile<Unit* volatile&>);
    static_assert(!NonVolatile<volatile Unit*>);
    static_assert(!NonVolatile<Unit* volatile*>);
    static_assert(!NonVolatile<volatile Unit**>);
}

TEST(Internal_Meta_Volatile, checks_arrays_and_initializer_lists) {
    static_assert(NonVolatile<const Unit(&)[2]>);
    static_assert(!NonVolatile<volatile Unit[2]>);
    static_assert(!NonVolatile<Array<volatile Unit, 2>>);
    static_assert(!NonVolatile<std::initializer_list<volatile Unit*>>);
    static_assert(!NonVolatile<Array<volatile Unit*, 2>[3]>);
}

TEST(Internal_Meta_Volatile, treats_smart_pointers_and_tuples_as_whole_values) {
    static_assert(NonVolatile<Shared<volatile Unit>>);
    static_assert(NonVolatile<Unique<volatile Unit>>);
    static_assert(NonVolatile<Tuple<volatile Unit>>);
    static_assert(!NonVolatile<volatile Shared<Unit>>);
}
