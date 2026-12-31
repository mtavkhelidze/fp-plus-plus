/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>> {};

template struct Reading<volatile int>;  // @fail-note is_non_volatile
