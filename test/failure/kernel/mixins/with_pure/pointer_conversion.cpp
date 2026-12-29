/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>> {};

int n = 42;
auto reading = Reading<bool>::pure(&n);  // @fail-note can_accept
