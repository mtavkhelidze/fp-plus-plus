/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

using fp::internal::meta::applied::type_arg;

template <typename, typename = bool>
struct F;

using A = type_arg<F<int>>;  // @fail constraint
