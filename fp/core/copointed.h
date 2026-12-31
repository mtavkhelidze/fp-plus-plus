/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_CORE_COPOINTED_H
#define __FP_CORE_COPOINTED_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/storage/enable_storage.h>
#include <fp/kernel/traits/is_pointed.h>

namespace fp::core {
template <template <typename> typename F>
struct Copointed {
    // @sig: extract :: F<A> -> A
    template <typename A>
        requires kernel::traits::IsPointed<F>
    static constexpr auto extract(const F<A>& fa) noexcept
      -> decltype(internal::storage::get(fa)) {
        return internal::storage::get(fa);
    }
};
}  // namespace fp::core

#endif  // __FP_CORE_COPOINTED_H
