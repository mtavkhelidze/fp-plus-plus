/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

fp::Vector<fp::Pair<int, int*>> rows;
auto value = fp::pack(rows);  // @fail-note can_accept
