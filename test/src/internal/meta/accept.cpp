/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <memory>

using namespace fp::data;
using fp::internal::meta::can_accept;

TEST(Internal_Meta_Accept, checks_qualifiers_before_decay) {
    static_assert(can_accept<const Unit&>);
    static_assert(can_accept<Unit&&>);
    static_assert(!can_accept<volatile Unit&>);
    static_assert(!can_accept<const char* volatile&>);
}

TEST(Internal_Meta_Accept, accepts_text_and_callables_at_the_cpp_boundary) {
    static_assert(can_accept<const char*>);
    static_assert(can_accept<const char[]>);
    static_assert(can_accept<Unit(Unit)>);
    static_assert(can_accept<Unit (*)(Unit)>);
}

TEST(Internal_Meta_Accept, rejects_data_ptrs_and_nullptr) {
    static_assert(!can_accept<int*>);
    static_assert(!can_accept<std::unique_ptr<Unit>>);
    static_assert(!can_accept<std::shared_ptr<Unit>>);
    static_assert(!can_accept<std::weak_ptr<Unit>>);
    static_assert(!can_accept<std::nullptr_t>);
    static_assert(!can_accept<const std::nullptr_t&>);
}

TEST(Internal_Meta_Accept, checks_declared_fields_even_if_empty) {
    static_assert(can_accept<Vector<Pair<int&, const char*>>>);
    static_assert(!can_accept<Vector<Pair<int, volatile Unit&>>>);
    static_assert(!can_accept<Vector<Tuple<std::nullptr_t>>>);
    static_assert(!can_accept<Array<int*, 0>>);
}

TEST(Internal_Meta_Accept, requires_a_known_value_representation) {
    struct Incomplete;
    static_assert(!can_accept<void>);
    static_assert(!can_accept<const void>);
    static_assert(!can_accept<Incomplete&>);
    static_assert(!can_accept<int[]>);
    static_assert(!can_accept<int() const>);
}
