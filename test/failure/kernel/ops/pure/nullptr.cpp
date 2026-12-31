/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

auto text = fp::pure<fp::Id>(nullptr);  // @fail-note CanPack
