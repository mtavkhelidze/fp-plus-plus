/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

using fp::internal::storage::Box;

volatile int xs[] = {1, 2};
Box box(xs);  // @fail-note Take a non-volatile snapshot first.
