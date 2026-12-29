/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 * SPDX-License-Identifier: MIT
 */

#ifndef __FP_DATA_EITHER_H
#define __FP_DATA_EITHER_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/applicative.h>
#include <fp/core/functor.h>
#include <fp/data/types.h>
#include <fp/internal/meta/meta.h>
#include <fp/kernel/mixins/with_pure.h>
#include <fp/kernel/traits/is_pure.h>

#include <concepts>
#include <functional>
#include <utility>
#include <variant>

namespace fp::data {
template <typename T>
struct EitherValue : kernel::mixins::pure::WithPure<EitherValue<T>> {};

template <internal::meta::IsFPValue L, internal::meta::IsFPValue R>
struct Either {
  private:
    using LV = EitherValue<L>;
    using RV = EitherValue<R>;

    std::variant<LV, RV> value;

    friend struct fp::core::Functor<fp::data::Either>;

    // @sig: Either<L, R> :: in_place_index<0> -> LV -> Either<L, R>
    explicit Either(std::in_place_index_t<0> /*unused*/, const LV& left)
        : value(std::in_place_index<0>, left) {}

    // @sig: Either<L, R> :: in_place_index<1> -> RV -> Either<L, R>
    explicit Either(std::in_place_index_t<1> /*unused*/, const RV& right)
        : value(std::in_place_index<1>, right) {}

  public:
    // @sig: left :: L -> Either<L, R>
    template <typename T = L>
        requires kernel::traits::HasPure<LV, T>
    static auto left(T&& value) -> Either {
        return Either{std::in_place_index<0>, LV::pure(std::forward<T>(value))};
    }

    // @sig: right :: R -> Either<L, R>
    template <typename T = R>
        requires kernel::traits::HasPure<RV, T>
    static auto right(T&& value) -> Either {
        return Either{std::in_place_index<1>, RV::pure(std::forward<T>(value))};
    }

    // @sig: is_left :: Either<L, R> -> Bool
    [[nodiscard]] auto is_left() const -> bool { return value.index() == 0; }

    // @sig: is_right :: Either<L, R> -> Bool
    [[nodiscard]] auto is_right() const -> bool { return value.index() == 1; }

    template <typename FnL, typename FnR>
        requires internal::meta::arrow::IsArrow<FnL, L>
              && internal::meta::arrow::IsArrow<FnR, R>
              && std::same_as<
                   internal::meta::arrow::arrow_result<FnL, L>,
                   internal::meta::arrow::arrow_result<FnR, R>>
    // @sig: fold :: Either<L, R> -> (L -> C) -> (R -> C) -> C
    auto fold(FnL&& on_left, FnR&& on_right) const
      -> internal::meta::arrow::arrow_result<FnL, L> {
        if (is_left()) {
            return std::invoke(
              std::forward<FnL>(on_left), LV::extract(std::get<0>(value))
            );
        }

        return std::invoke(
          std::forward<FnR>(on_right), RV::extract(std::get<1>(value))
        );
    }
};

template <typename L, typename R>
using Left = Either<L, R>;

template <typename L, typename R>
using Right = Either<L, R>;

}  // namespace fp::data

namespace fp::kernel::ops {

// @sig: left :: CanPack L => L -> Left<cast<L>, R>
template <typename R = data::Nothing, internal::meta::CanPack L>
inline auto left(L&& value) -> data::Left<internal::meta::cast<L>, R> {
    return data::Left<internal::meta::cast<L>, R>::left(std::forward<L>(value));
}

// @sig: right :: CanPack R => R -> Right<L, cast<R>>
template <typename L = data::Nothing, internal::meta::CanPack R>
inline auto right(R&& value) -> data::Right<L, internal::meta::cast<R>> {
    return data::Right<L, internal::meta::cast<R>>::right(
      std::forward<R>(value)
    );
}

// @sig: is_left :: Either<L, R> -> Bool
template <typename L, typename R>
[[nodiscard]] inline auto is_left(const data::Either<L, R>& either) -> bool {
    return either.is_left();
}

// @sig: is_right :: Either<L, R> -> Bool
template <typename L, typename R>
[[nodiscard]] inline auto is_right(const data::Either<L, R>& either) -> bool {
    return either.is_right();
}

}  // namespace fp::kernel::ops

namespace fp::core {

template <>
struct Functor<data::Either> {
    // @sig: map :: (A -> B) -> Either<L, A> -> Either<L, B>
    template <typename Fn>
    static auto map(Fn&& f) {
        return [f = std::forward<Fn>(f)]<typename L, typename A>(
                 const data::Either<L, A>& either
               ) -> auto {
            using B = internal::meta::arrow::arrow_result<Fn, A>;
            using BC = internal::meta::cast<B>;
            using Result = data::Either<L, BC>;

            if (either.is_left()) {
                return Result{
                  std::in_place_index<0>, std::get<0>(either.value)
                };
            }

            return Result::right(
              std::invoke(
                f, data::EitherValue<A>::extract(std::get<1>(either.value))
              )
            );
        };
    }
};

template <>
struct Applicative<data::Either> {
    // @sig: ap :: Either<L, A -> B> -> Either<L, A> -> Either<L, B>
    template <typename L, typename Fn>
    static auto ap(const data::Either<L, Fn>& ff) {
        return [ff]<typename A>(const data::Either<L, A>& fa) -> auto {
            using B = internal::meta::arrow::arrow_result<Fn, A>;
            using BC = internal::meta::cast<B>;
            using Result = data::Either<L, BC>;

            return ff.fold(
              [](const L& error) -> Result { return Result::left(error); },
              [&fa](const Fn& f) -> Result {
                  return fa.fold(
                    [](const L& error) -> Result {
                        return Result::left(error);
                    },
                    [&f](const A& value) -> Result {
                        return Result::right(std::invoke(f, value));
                    }
                  );
              }
            );
        };
    }
};

}  // namespace fp::core

#endif  // __FP_DATA_EITHER_H
