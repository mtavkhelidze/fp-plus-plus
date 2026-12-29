/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <memory>

using namespace fp::data;
using namespace fp::internal::meta::pointer;

TEST(Internal_Meta_Pointer, recognises_data_pointers_without_decaying_arrays) {
    static_assert(is_data_ptr<const Unit* const&>);
    static_assert(is_data_ptr<void*>);
    static_assert(is_data_ptr<const char*>);
    static_assert(!is_data_ptr<decltype("hello")>);
    static_assert(!is_data_ptr<decltype(nullptr)>);
}

TEST(Internal_Meta_Pointer, excludes_functions_and_function_pointers) {
    using Fn = Unit(Unit) noexcept;
    static_assert(!is_data_ptr<Fn&>);
    static_assert(!is_data_ptr<Fn* const&>);
}

TEST(Internal_Meta_Pointer, recognises_standard_smart_pointers) {
    using Deleter = void (*)(Unit*);
    static_assert(is_smart_ptr<std::unique_ptr<Unit, Deleter>>);
    static_assert(is_smart_ptr<const std::shared_ptr<Unit>&>);
    static_assert(is_smart_ptr<std::weak_ptr<Unit>&&>);
    static_assert(!is_smart_ptr<Unit*>);
    static_assert(!is_data_ptr<std::shared_ptr<Unit>>);
}
