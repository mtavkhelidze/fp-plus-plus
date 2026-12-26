/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

using fp::internal::storage::Box;

const char* volatile text = "hello";
Box box(text);  // @fail-note Take a non-volatile snapshot first.
