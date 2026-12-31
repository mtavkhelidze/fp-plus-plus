/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>> {};

volatile short value = 42;
auto reading = fp::pure<Reading>(value);  // @fail-note is_non_volatile
