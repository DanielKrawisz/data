// Copyright (c) 2025 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/transpose.hpp>
#include <data/math/combinatorics.hpp>
#include <data/math/linear/space.hpp>

namespace data::math {

    template <Field X, size_type A> using vector = array<X, A>;
    template <Field X, size_type A, size_type B> using matrix = array<X, A, B>;

    template <Field X, size_type A, size_type B> constexpr X det (const matrix<X, A, B> &);

    template <Field X, size_type A, size_type B> constexpr bool invertable (const matrix<X, A, B> &);
    template <Field X, size_type A> matrix<X, A, A> invert (const matrix<X, A, A> &);
    template <Field X, size_type A, size_type B> matrix<X, B, A> transpose (const matrix<X, A, B> &);
    template <Field X, size_type A> X tr (const matrix<X, A, A> &);

    template <Field X, size_type A> matrix<X, A, A> identity ();

    template<Field X, size_type dim, size_type order>
    using tensor = typename seq_to_array_params<
            meta::repeat_value<dim, order>
        >::template apply<X>;

    template <Field X, size_type A, size_type B> constexpr bool inline invertable (const matrix<X, A, B> &x) {
        return det (x) != X {};
    }

    template <Field X, size_type A> X tr (const matrix<X, A, A> &x) {
        X result {};
        for (size_type i = 0; i < A; i++) result += x[i, i];
        return result;
    }

    template <Field X, size_type A, size_type B> constexpr X inline det (const matrix<X, A, B> &m) {
        if constexpr (A != B)
            return X {};
        else {
            std::vector<size_type> indices (A);
            for (int i = 0; i < A; i++) indices [i] = i;
            permutations<size_type> perm {cross<size_type> (std::move (indices))};

            X Det {0};
            int sign = 1;
            for (auto i = perm.begin (); i != perm.end (); i++) {
                X term {1};
                for (int j = 0; j < A; j++) term *= m[j, (*i)[j]];
                if (sign > 0) Det += term;
                else Det -= term;
                sign = -sign;
            }

            return Det;
        }
    }

    template <Field X, size_type A> matrix<X, A, A> identity () {
        matrix<X, A, A> I {};
        for (int i = 0; i < A; i++) I[i, i] = X {1};
        return I;
    }

    template <Field X, size_type A, size_type B> matrix<X, B, A> inline transpose (const matrix<X, A, B> &x) {
        return data::transpose<> (x);
    }

    template <Field X, size_type N> matrix<X, N, N> invert (const matrix<X, N, N> &A) {
        matrix<X, N, N> I = identity<X, N> ();

        matrix<X, N, N> M = I;
        matrix<X, N, N> AM = A;
        // we calculate successive coefficients of the characteristic polynomial here.
        // the last one will be the det.
        X c = -tr (A);

        for (size_type k = 2; k <= N; k++) {
            M = AM + I * c;
            AM = A * M;
            c = -tr (AM) / k;
        }

        if (c == 0) throw division_by_zero {};

        return -M / c;
    }

}
