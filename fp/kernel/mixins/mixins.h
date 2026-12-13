/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_MIXINS_MIXINS_H
#define __FP_KERNEL_MIXINS_MIXINS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/mixins/with_applicative.h>
#include <fp/kernel/mixins/with_functor.h>
#include <fp/kernel/mixins/with_monad.h>
#include <fp/kernel/mixins/with_pure.h>

namespace fp::kernel::mixins {
using namespace fp::kernel::mixins::applicative;
using namespace fp::kernel::mixins::functor;
using namespace fp::kernel::mixins::monad;
using namespace fp::kernel::mixins::pure;
}  // namespace fp::kernel::mixins

#endif  // __FP_KERNEL_MIXINS_MIXINS_H
