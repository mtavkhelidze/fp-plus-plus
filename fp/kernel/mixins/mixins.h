/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_MIXINS_MIXINS_H
#define __FP_KERNEL_MIXINS_MIXINS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/mixins/with_apply.h>
#include <fp/kernel/mixins/with_copointed.h>
#include <fp/kernel/mixins/with_flat_map.h>
#include <fp/kernel/mixins/with_functor.h>
#include <fp/kernel/mixins/with_monad.h>

namespace fp::kernel::mixins {
using namespace fp::kernel::mixins::apply;
using namespace fp::kernel::mixins::copointed;
using namespace fp::kernel::mixins::flat_map;
using namespace fp::kernel::mixins::functor;
using namespace fp::kernel::mixins::monad;
}  // namespace fp::kernel::mixins

#endif  // __FP_KERNEL_MIXINS_MIXINS_H
