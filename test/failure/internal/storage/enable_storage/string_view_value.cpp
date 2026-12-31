/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

#include <string_view>

template <typename A>
struct Reading : fp::internal::storage::EnableStorage<Reading<A>> {};

template struct Reading<std::string_view>;  // @fail-note IsFPValue
