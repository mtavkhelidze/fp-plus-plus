/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

const char* volatile text = "hello";
auto value = fp::pack(text);  // @fail-note is_non_volatile
