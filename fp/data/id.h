/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_DATA_ID_H
#define __FP_DATA_ID_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/cast.h>
#include <fp/internal/storage/enable_storage.h>
#include <fp/kernel/mixins/mixins.h>

namespace fp::data {
template <internal::meta::IsFPValue A>
struct Id
    : internal::storage::EnableStorage<Id<A>>
    , kernel::mixins::WithCopointed<Id<A>>
    , kernel::mixins::WithFunctor<Id<A>>
    , kernel::mixins::WithApply<Id<A>>
    , kernel::mixins::WithFlatMap<Id<A>> {};
}  // namespace fp::data

#endif  // __FP_DATA_ID_H
