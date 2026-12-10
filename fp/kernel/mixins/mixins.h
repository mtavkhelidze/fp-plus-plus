/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_MIXINS_MIXINS_H
#define __FP_KERNEL_MIXINS_MIXINS_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  //  FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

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
