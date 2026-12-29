/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

#include <memory>

auto value = fp::pack(std::weak_ptr<int>{});  // @fail-note can_accept
