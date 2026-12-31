<!--
 Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
-->

# Mixin tests

Check `has_*` and compare each method with its free call on the same
input. [WithFunctor](with_functor.cpp) shows how `.map` depends on the
callable and value type. Test the behaviour of [free operations](../ops/)
separately. See [testing](../../../../docs/dev/testing.md).
