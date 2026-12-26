/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

using fp::internal::storage::Box;

volatile short value = 42;
Box<int> box(value);  // @fail-note Take a non-volatile snapshot first.
