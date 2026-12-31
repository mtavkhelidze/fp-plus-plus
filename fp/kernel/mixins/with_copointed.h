/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_KERNEL_MIXINS_WITH_COPOINTED_H
#define __FP_KERNEL_MIXINS_WITH_COPOINTED_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/extract.h>

namespace fp::kernel::mixins::copointed {
template <typename FA>
struct WithCopointed {
    // @sig: F<A>.extract :: A
    [[nodiscard]] constexpr auto extract() const -> decltype(auto)
        requires requires(const FA& fa) { ops::extract(fa); }
    {
        return ops::extract(static_cast<const FA&>(*this));
    }
};
}  // namespace fp::kernel::mixins::copointed

#endif  // __FP_KERNEL_MIXINS_WITH_COPOINTED_H
