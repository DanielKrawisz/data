// Copyright (c) 2025 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/list.hpp>
#include <data/take.hpp>
#include <data/for_each.hpp>

namespace data {

    template <typename M> concept IterableMap =
        ConstIterable<M> && Map<M,
            decltype (std::declval<const M> ().begin ()->Key),
            decltype (std::declval<const M> ().begin ()->Value)>;

    template <typename T, typename F>
    requires ConstIterable<T>
    T select (const T &x, F &&satisfies);

    template <typename T, typename F>
    requires ConstIterable<T>
    T inline select (const T &x, F &&satisfies) {
        T result;

        if constexpr (IterableQueue<T>) { // takes care of list
            T result;
            for (const auto &z : x) if (satisfies (z)) result <<= z;
            return result;
        } else if constexpr (IterableStack<T> ) { // stacks and ordered sequence
            T result;
            for (const auto &z : x) if (satisfies (z)) result >>= z;
            return reverse (result);
        // TODO there is a problem here because x.begin ()->Key doesn't necessarily exist.
        // if it doesn't, then this function won't compile even if another case is ok.
        } else if constexpr (IterableMap<T>) { // takes care of map.
            T result;
            for (const auto &[k, v] : x) if (satisfies (v)) result = insert (result, k, v);
            return result;
        // we also need set and cross.
        } else if constexpr (IterableSet<T>) {
            T result;
            for (const auto &v : x) if (satisfies (v)) result = insert (result, v);
            return result;
        } else if constexpr (moved_vector_constructible<T> ){
            stack<size_type> satisfied;
            for (size_type i = 0; i < data::size (x); i++) if (satisfies (x[i])) satisfied >>= i;
            satisfied = data::reverse (satisfied);

            typename T::vector result (data::size (satisfied));

            for (size_type i = 0; i < data::size (satisfied); i++) {
                result[i] = x[data::first (satisfied)];
                satisfied = data::rest (satisfied);
            }

            return T (std::move (result));
        }
    }

}
