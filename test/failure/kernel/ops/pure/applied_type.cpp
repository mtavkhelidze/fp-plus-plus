/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>> {};

auto reading = fp::pure<Reading<double>>(42);  // @fail no matching function
