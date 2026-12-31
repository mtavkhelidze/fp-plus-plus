/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

auto reading = fp::pure<fp::Id<double>>(42);  // @fail no matching function
