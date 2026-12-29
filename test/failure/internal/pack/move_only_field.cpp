/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#include <fp/fp.h>

#include <memory>

struct Value {
    std::unique_ptr<fp::Unit> field;
};

fp::Tuple<Value, const char*> row;
auto value = fp::pack(row);  // @fail-note can_pack
