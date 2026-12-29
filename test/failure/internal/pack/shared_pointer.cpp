/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

#include <memory>

auto input = fp::Tuple{std::make_shared<int>(42)};
auto value = fp::pack(input);  // @fail-note can_accept
