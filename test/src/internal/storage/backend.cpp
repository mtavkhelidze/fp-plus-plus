/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

using namespace fp;
using namespace fp::internal::storage;

TEST(Internal_Storage_Backend, stores_fundamental_payloads_inline) {
    static_assert(std::is_same_v<Backend<const int>, StorageStack<const int>>);
    static_assert(std::is_same_v<Backend<double>, StorageStack<double>>);
}

TEST(Internal_Storage_Backend, shares_non_fundamental_payloads) {
    static_assert(std::is_same_v<Backend<String>, StorageBox<String>>);
    static_assert(
      std::is_same_v<Backend<Vector<int>>, StorageBox<Vector<int>>>
    );
    static_assert(std::is_same_v<Backend<Unit>, StorageBox<Unit>>);
}
