/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

volatile short value = 42;
auto reading = fp::pure<fp::Id>(value);  // @fail-note is_non_volatile
