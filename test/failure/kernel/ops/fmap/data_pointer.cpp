/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

auto address = [](const int& x) { return &x; };
auto fa = fp::right<fp::String>(42);
auto result = fp::fmap(address)(fa);  // @fail-note CanPack
