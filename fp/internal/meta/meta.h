/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_INTERNAL_META_META_H
#define __FP_INTERNAL_META_META_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/applied.h>
#include <fp/internal/meta/array.h>
#include <fp/internal/meta/arrow.h>
#include <fp/internal/meta/cast.h>
#include <fp/internal/meta/kleisli.h>
#include <fp/internal/meta/other_type.h>
#include <fp/internal/meta/rebind.h>
#include <fp/internal/meta/string.h>
#include <fp/internal/meta/value_type.h>
#include <fp/internal/meta/volitile.h>

namespace fp::internal::meta {
using namespace applied;
using namespace arrow;
using namespace kleisli;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_META_H
