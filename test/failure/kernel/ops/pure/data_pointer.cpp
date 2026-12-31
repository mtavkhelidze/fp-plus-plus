/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

int n = 42;
auto reading = fp::pure<fp::Id>(&n);  // @fail-note CanPack
