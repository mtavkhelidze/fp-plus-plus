/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_KERNEL_OPS_OPS_H
#define __FP_KERNEL_OPS_OPS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/kernel/ops/always.h>
#include <fp/kernel/ops/andThen.h>
#include <fp/kernel/ops/ap.h>
#include <fp/kernel/ops/arrays.h>
#include <fp/kernel/ops/as.h>
#include <fp/kernel/ops/compose.h>
#include <fp/kernel/ops/discard.h>
#include <fp/kernel/ops/dollar.h>
#include <fp/kernel/ops/extract.h>
// #include <fp/kernel/ops/fish.h>
#include <fp/kernel/ops/flatMap.h>
#include <fp/kernel/ops/flip.h>
#include <fp/kernel/ops/fmap.h>
#include <fp/kernel/ops/fproduct.h>
#include <fp/kernel/ops/identity.h>  // no tests, just works
#include <fp/kernel/ops/lift.h>
#include <fp/kernel/ops/map2.h>
#include <fp/kernel/ops/pipe.h>
#include <fp/kernel/ops/product.h>
#include <fp/kernel/ops/pure.h>
#include <fp/kernel/ops/zip.h>

#endif  // __FP_KERNEL_OPS_OPS_H
