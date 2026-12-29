/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

#include <initializer_list>

std::initializer_list<volatile int> xs = {1, 2};
auto value = fp::pack(xs);  // @fail-note is_non_volatile
