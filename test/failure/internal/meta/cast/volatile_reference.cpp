/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

fp::cast<volatile int&> x;  // @fail-note is_non_volatile
