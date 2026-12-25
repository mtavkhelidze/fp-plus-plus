/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

using fp::internal::meta::applied::type_arg;

using A = type_arg<fp::Array<int, 3>, 2>;  // @fail constraint
