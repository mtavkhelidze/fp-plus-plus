/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

#include <memory>

struct Value {
    std::unique_ptr<fp::Unit> field;
};

Value x;
auto value = fp::pack(x);  // @fail-note can_pack
