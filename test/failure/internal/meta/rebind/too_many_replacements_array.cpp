/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

using fp::internal::meta::rebind;

using A = rebind<fp::Array<int, 3>, bool, double>;  // @fail constraint
