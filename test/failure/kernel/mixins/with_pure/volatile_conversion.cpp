/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>> {};

volatile short value = 42;
auto reading = Reading<int>::pure(value);  // @fail-note is_non_volatile
