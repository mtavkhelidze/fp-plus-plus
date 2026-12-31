/**
 * Copyright 2026 Misha Tavkhelidze <misha.tavkhelidze@gmail.com>.
 */

#ifndef __FP_DATA_EITHER_H
#define __FP_DATA_EITHER_H
#pragma once

#ifndef __FP_INTERNAL_INCLUDES
#error "Do not include this header directly. Use #include <fp/fp.h> instead."
#endif  // __FP_INTERNAL_INCLUDES

#include <fp/core/apply.h>
#include <fp/core/functor.h>
#include <fp/data/types.h>
#include <fp/internal/meta/meta.h>
#include <fp/internal/pack.h>
#include <fp/internal/storage/backend.h>

#include <concepts>
#include <functional>
#include <utility>
#include <variant>

namespace fp::data {
template <internal::meta::IsFPValue L, internal::meta::IsFPValue R>
struct Either {
  private:
    using LV = internal::storage::Backend<L>;
    using RV = internal::storage::Backend<R>;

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
    template <internal::meta::CanPack T = L>
        requires requires(T&& x) {
            {
                internal::pack::forward(std::forward<T>(x))
            } -> std::convertible_to<L>;
        }
    static auto left(T&& value) -> Either {
        return Either{
          std::in_place_index<0>,
          LV::put(internal::pack::forward(std::forward<T>(value)))
        };
    }

    // @sig: right :: R -> Either<L, R>
    template <internal::meta::CanPack T = R>
        requires requires(T&& x) {
            {
                internal::pack::forward(std::forward<T>(x))
            } -> std::convertible_to<R>;
        }
    static auto right(T&& value) -> Either {
        return Either{
          std::in_place_index<1>,
          RV::put(internal::pack::forward(std::forward<T>(value)))
        };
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
    auto fold(const FnL& on_left, const FnR& on_right) const
      -> internal::meta::arrow::arrow_result<FnL, L> {
        if (is_left()) {
            return std::invoke(on_left, std::get<0>(value).get());
        }

        return std::invoke(on_right, std::get<1>(value).get());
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
    // @sig: map :: (A -> B, Either<L, A>) -> Either<L, cast<B>>
    template <typename Fn, typename L, typename A>
    static auto map(const Fn& f, const data::Either<L, A>& either) {
        using B = internal::meta::arrow::arrow_result<Fn, A>;
        using Result = data::Either<L, internal::meta::cast<B>>;

        if (either.is_left()) {
            return Result{std::in_place_index<0>, std::get<0>(either.value)};
        }

        return Result::right(std::invoke(f, std::get<1>(either.value).get()));
    }
};

template <>
struct Apply<data::Either> {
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
