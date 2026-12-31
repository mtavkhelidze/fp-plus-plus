/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>
#include <utility>

namespace fp::test {
template <typename A>
struct Incomplete;

template <typename A>
struct Stored : internal::storage::EnableStorage<Stored<A>> {
    // @sig: value :: Stored<A> -> A
    [[nodiscard]] constexpr auto value() const -> const A& {
        return this->get();
    }
};

template <typename A>
struct Sample {
    A value;
};
}  // namespace fp::test

namespace fp::core {
template <>
struct Pointed<test::Sample> {
    // @sig: pure :: T -> Sample<cast<T>>
    template <typename T>
    static auto pure(T&& x) -> test::Sample<cast<T>> {
        return {pack(std::forward<T>(x))};
    }
};
}  // namespace fp::core

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

TEST(Core_Pointed, construction_needs_neither_extract_nor_map) {
    static_assert(is_pointed<Stored>);
    static_assert(!has_extract<Stored<Unit>>);
    static_assert(!is_functor<Stored>);

    auto fa = pure<Stored>("north");
    static_assert(std::is_same_v<decltype(fa), Stored<String>>);
    EXPECT_EQ(fa.value(), "north");
}

TEST(Core_Pointed, requires_a_unary_instance) {
    static_assert(!is_pointed<Incomplete>);
    static_assert(!is_pointed<Either>);
    static_assert(!is_pointed<Vector>);
}

TEST(Core_Pointed, custom_instance_owns_its_value) {
    static_assert(is_pointed<Sample>);
    static_assert(!is_functor<Sample>);

    auto fa = pure<Sample>(42);
    static_assert(std::is_same_v<decltype(fa), Sample<int>>);
    EXPECT_EQ(fa.value, 42);
}
