/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

using fp::internal::meta::rebind;

template <typename...>
struct F;

using A = rebind<F<int, double>, bool, int, double>;  // @fail constraint
