/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

fp::cast<volatile int**> ptr;  // @fail-note is_non_volatile
