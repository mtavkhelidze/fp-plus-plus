/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>> {};

int n = 42;
auto reading = fp::pure<Reading>(&n);  // @fail-note CanPack
