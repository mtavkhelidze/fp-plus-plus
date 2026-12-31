/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fixtures.h>
#include <fp/fp.h>
#include <gtest/gtest.h>

#include <type_traits>

namespace fp::test {
template <typename A>
struct StorageOnly : internal::storage::EnableStorage<StorageOnly<A>> {
    // @sig: StorageOnly :: A -> StorageOnly<A>
    explicit StorageOnly(A);
};

template <typename A>
struct Observation {
    A value;
};
}  // namespace fp::test

namespace fp::core {
template <>
struct Copointed<test::Observation> {
    // @sig: extract :: Observation<A> -> A
    template <typename A>
    static constexpr auto extract(const test::Observation<A>& fa) -> const A& {
        return fa.value;
    }
};
}  // namespace fp::core

using namespace fp;
using namespace fp::kernel::traits;
using namespace fp::test;

TEST(Core_Copointed, default_instance_requires_pointed_and_storage) {
    static_assert(!is_pointed<StorageOnly>);
    static_assert(!is_copointed<StorageOnly>);
    static_assert(is_copointed<StructPointed>);
    static_assert(!has_extract<StructPointed<Unit>>);

    const auto fa = pure<StructPointed>("north");
    static_assert(std::is_same_v<decltype(extract(fa)), const String&>);
    EXPECT_EQ(extract(fa), "north");
}

TEST(Core_Copointed, custom_instance_reads_an_existing_value_without_pure) {
    static_assert(!is_pointed<Observation>);
    static_assert(is_copointed<Observation>);

    const auto fa = Observation{42};
    EXPECT_EQ(&extract(fa), &fa.value);
}
