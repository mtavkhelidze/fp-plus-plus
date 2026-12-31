/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_MIXINS_WITH_MONAD_H
#define __FP_KERNEL_MIXINS_WITH_MONAD_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/kernel/mixins/with_apply.h>
#include <fp/kernel/mixins/with_flat_map.h>
#include <fp/kernel/mixins/with_functor.h>

namespace fp::kernel::mixins::monad {

template <typename FA>
struct WithMonad
    : functor::WithFunctor<FA>
    , apply::WithApply<FA>
    , flat_map::WithFlatMap<FA> {};

}  // namespace fp::kernel::mixins::monad

#endif  // __FP_KERNEL_MIXINS_WITH_MONAD_H
