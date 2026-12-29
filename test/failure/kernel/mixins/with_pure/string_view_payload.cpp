/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

#include <string_view>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>> {};

template struct Reading<std::string_view>;  // @fail-note IsFPValue
