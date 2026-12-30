/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

#include <memory>

auto value = fp::pack(std::make_unique<int>());  // @fail-note can_accept
