/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_LAWS_APPLICATIVE_LAWS_H
#define __FP_LAWS_APPLICATIVE_LAWS_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  //  __FP_INTERNAL_INCLUDES

#include <fp/internal/meta/meta.h>
#include <fp/kernel/ops/ops.h>

#include <type_traits>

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
        requires internal::meta::arrow::IsArrow<Fn, A>
    static auto homomorphism(const Fn& f, const A& a) -> bool {
        auto ff = kernel::ops::pure<F>(f);
        auto fa = kernel::ops::pure<F>(a);
        return kernel::ops::extract(kernel::ops::ap(ff)(fa))
            == kernel::ops::extract(kernel::ops::pure<F>(f(a)));
    }

    // Law 3: Interchange — ap(ff, pure(a)) == ap(pure(f => f(a)), ff)
    template <typename Fn, typename A>
        requires internal::meta::arrow::IsArrow<Fn, A>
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
        requires internal::meta::arrow::IsArrow<Gn, A>
              && internal::meta::arrow::
                   IsArrow<Fn, internal::meta::arrow::arrow_result<Gn, A>>
    static auto composition(const F<Fn>& ff, const F<Gn>& fg, const F<A>& fa)
      -> bool {
        auto composeFn = [](const Fn& f) {
            return [f](const Gn& g) { return kernel::ops::compose(f, g); };
        };
        auto ff_composed = kernel::ops::ap(kernel::ops::pure<F>(composeFn))(ff);
        auto fg_composed = kernel::ops::ap(ff_composed)(fg);
        auto lhs = kernel::ops::extract(kernel::ops::ap(fg_composed)(fa));
        auto rhs =
          kernel::ops::extract(kernel::ops::ap(ff)(kernel::ops::ap(fg)(fa)));
        return lhs == rhs;
    }

    // @sig: fmap_consistency :: (A -> B, F<A>) -> Bool
    template <typename Fn, typename A>
    static auto fmap_consistency(const Fn& f, const F<A>& fa) -> bool {
        namespace ops = kernel::ops;
        auto by_map = ops::fmap(f);
        auto by_ap = ops::ap(ops::pure<F>(f));

        static_assert(
          std::is_same_v<decltype(by_map(fa)), decltype(by_ap(fa))>
        );
        return ops::extract(by_map(fa)) == ops::extract(by_ap(fa));
    }
};

}  // namespace fp::laws
#endif  // __FP_LAWS_APPLICATIVE_LAWS_H
