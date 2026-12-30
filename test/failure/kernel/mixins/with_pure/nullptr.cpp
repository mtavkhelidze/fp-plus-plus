/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

template <typename A>
struct Reading : fp::kernel::mixins::WithPure<Reading<A>> {};

auto text = Reading<fp::String>::pure(nullptr);  // @fail-note can_accept
