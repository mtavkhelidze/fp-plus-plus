/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

fp::cast<decltype(nullptr)> x;  // @fail-note can_accept
