/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

template <typename A>
struct Reading {};

template <>
struct fp::core::Pointed<Reading> {
    static auto pure(fp::Unit) -> Reading<fp::Unit>;
    static auto pure(int) -> Reading<double>;
};

static_assert(fp::kernel::traits::is_pointed<Reading>);
auto reading = fp::pure<Reading>(42);  // @fail no matching function
