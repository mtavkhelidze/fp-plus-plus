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

#include <fp/internal/meta/arrow.h>
#include <fp/internal/meta/cast.h>
#include <fp/internal/meta/inner_type.h>
#include <fp/internal/meta/instance.h>
#include <fp/internal/meta/kleisli.h>
#include <fp/internal/meta/outer_type.h>
#include <fp/internal/meta/rebind.h>
#include <fp/internal/meta/tools.h>

namespace fp::internal::meta {
using namespace arrow;
using namespace cast;
using namespace inner_type;
using namespace instance;
using namespace kleisli;
using namespace outer_type;
using namespace rebind;
using namespace tools;
}  // namespace fp::internal::meta

#endif  // __FP_INTERNAL_META_META_H
