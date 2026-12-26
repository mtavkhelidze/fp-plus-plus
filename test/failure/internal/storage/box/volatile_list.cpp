/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

#include <initializer_list>

using fp::internal::storage::Box;

std::initializer_list<volatile int> xs = {1, 2};
Box box(xs);  // @fail-note Take a non-volatile snapshot first.
