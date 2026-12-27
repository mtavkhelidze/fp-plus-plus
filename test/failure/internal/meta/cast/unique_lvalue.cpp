/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

fp::cast<fp::Unique<fp::Unit>&> p;  // @fail-note is_convertible_v
