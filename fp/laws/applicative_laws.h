/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_LAWS_APPLICATIVE_LAWS_H
#define __FP_LAWS_APPLICATIVE_LAWS_H
#pragma once

#ifndef FP_PLUS_PLUS_INCLUDED_FROM_FP_FP
#error "This file must be included from <fp/fp.h>"
#endif  //  FP_PLUS_PLUS_INCLUDED_FROM_FP_FP

#include <fp/internal/meta/meta.h>
#include <fp/kernel/ops/ops.h>
#include <fp/kernel/traits/traits.h>

namespace fp::laws {

template <template <typename> typename F>
    requires kernel::traits::IsApplicative<F>
struct ApplicativeLaws {
    // Law 1: Identity — ap(pure(identity), fa) == fa
    template <typename A>
    static auto identity(const F<A>& fa) -> bool {
        auto ff = kernel::ops::pure<F>(kernel::ops::identity);
        return kernel::ops::extract(kernel::ops::ap(ff)(fa))
            == kernel::ops::extract(fa);
    }

    // Law 2: Homomorphism — ap(pure(f), pure(a)) == pure(f(a))
    template <typename Fn, typename A>
        requires internal::meta::arrow::is_arrow<Fn, A>
    static auto homomorphism(Fn&& f, const A& a) -> bool {
        auto ff = kernel::ops::pure<F>(f);
        auto fa = kernel::ops::pure<F>(a);
        return kernel::ops::extract(kernel::ops::ap(ff)(fa))
            == kernel::ops::extract(kernel::ops::pure<F>(f(a)));
    }

    // Law 3: Interchange — ap(ff, pure(a)) == ap(pure(f => f(a)), ff)
    template <typename Fn, typename A>
        requires internal::meta::arrow::is_arrow<Fn, A>
    static auto interchange(const F<Fn>& ff, const A& a) -> bool {
        auto fa = kernel::ops::pure<F>(a);
        auto lhs = kernel::ops::extract(kernel::ops::ap(ff)(fa));
        auto applyA = [a](const Fn& f) -> auto { return f(a); };
        auto rhs = kernel::ops::extract(
          kernel::ops::ap(kernel::ops::pure<F>(applyA))(ff)
        );
        return lhs == rhs;
    }

    // Law 4: Composition — ap(ap(ap(pure(compose), ff), fg), fa) == ap(ff,
    // ap(fg, fa))
    template <typename Fn, typename Gn, typename A>
        requires internal::meta::arrow::is_arrow<Gn, A>
              && internal::meta::arrow::
                   is_arrow<Fn, internal::meta::arrow::arrow_result<Gn, A>>
    static auto composition(const F<Fn>& ff, const F<Gn>& fg, const F<A>& fa)
      -> bool {
        auto composeFn = [](const Fn& f) {
            return [f](const Gn& g) { return kernel::ops::compose(f, g); };
        };
        auto ff_composed = kernel::ops::ap(kernel::ops::pure<F>(composeFn))(ff);
        auto fg_composed = kernel::ops::ap(ff_composed)(fg);
        auto lhs = kernel::ops::extract(kernel::ops::ap(fg_composed)(fa));
        auto rhs = kernel::ops::extract(
          kernel::ops::ap(ff)(kernel::ops::ap(fg)(fa))
        );
        return lhs == rhs;
    }
};

}  // namespace fp::laws
#endif  // __FP_LAWS_APPLICATIVE_LAWS_H
