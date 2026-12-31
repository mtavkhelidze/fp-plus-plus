/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#include <fp/fp.h>

struct Once {
    auto operator()(int) && -> int;
};

auto fa = fp::right<fp::String>(42);
auto result = fp::fmap(Once{})(fa);  // @fail-note IsArrow
