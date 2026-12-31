/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

template <typename A>
struct Reading {};

template <>
struct fp::core::Copointed<Reading> {
    static auto extract(const Reading<fp::Unit>&) -> const fp::Unit&;
    static auto extract(const Reading<int>&) -> int;
};

static_assert(fp::kernel::traits::is_copointed<Reading>);
auto n = fp::extract(Reading<int>{});  // @fail no match
