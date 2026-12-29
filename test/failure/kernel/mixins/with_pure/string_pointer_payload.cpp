/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>> {};

template struct Reading<const char*>;  // @fail-note IsFPValue
