// Copyright (c) 2019-2022 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/math/number/prime.hpp>
#include <data/math/number/modular.hpp>
#include <data/math/field.hpp>
#include <data/math/number/extended_euclidian.hpp>
#include <data/math/algebra.hpp>
#include <data/set.hpp>

namespace data::math {
    // Note: decltype mod must also satisfy Natural or else the degree won't be correct.
    // note: we assume mod to be irriducible.
    template <auto mod, Natural N = decltype (mod)>
    struct GF2 {

        static constexpr unsigned Degree = max (bit_width (mod), size_type {1}) - 1;

        // the operations we use applied to N as numeric operations.

        constexpr static unsigned degree (const N &n) {
            return max (bit_width (n), size_type {1}) - 1;
        }

        constexpr static N reduce (const N &);

        constexpr static N negate (const N &);

        constexpr static N plus (const N &, const N &);
        constexpr static N minus (const N &, const N &);

        constexpr static N inverse (const N &);

        constexpr static N times (const N &, const N &);
        constexpr static N divide (const N &, const N &);

        constexpr static N compose (const N &, const N &);

        static N &modulus ();

        N Value;

        template <typename... P>
        requires requires (P... p) {
            { N (p...) };
        } constexpr GF2 (P... p);

        constexpr GF2 (const N &v);

        constexpr GF2 (N &&v);

        constexpr GF2 operator + (const GF2 &x) const;
        constexpr GF2 operator - (const GF2 &x) const;

        constexpr GF2 operator * (const GF2 &x) const;

        constexpr GF2 operator - () const;

        constexpr GF2 operator ~ () const;
        constexpr GF2 operator / (const GF2 &x) const;

        constexpr GF2 operator () (const GF2 &x) const;

        constexpr GF2 &operator += (const GF2 &x);
        constexpr GF2 &operator -= (const GF2 &x);
        constexpr GF2 &operator *= (const GF2 &x);
        constexpr GF2 &operator /= (const GF2 &x);

        // multiply by x.
        constexpr static N mulx (const N &);
    };

    template <auto mod, Natural N>
    template <typename... P>
    requires requires (P... p) {
        { N (p...) };
    } constexpr GF2<mod, N>::GF2 (P... p): Value (p...) {
        Value = reduce (Value);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N>::GF2 (const N &v): Value (v) {
        Value = reduce (Value);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N>::GF2 (N &&v): Value (std::move (v)) {
        Value = reduce (Value);
    }

    template <auto mod, Natural N>
    constexpr N GF2<mod, N>::negate (const N &x) {
        return x;
    }

    template <auto mod, Natural N>
    constexpr N GF2<mod, N>::plus (const N &a, const N &b) {
        return reduce (a) ^ reduce (b);
    }

    template <auto mod, Natural N>
    constexpr N GF2<mod, N>::minus (const N &a, const N &b) {
        return reduce (a) ^ reduce (b);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> &GF2<mod, N>::operator += (const GF2 &x) {
        return *this = *this + x;
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> &GF2<mod, N>::operator -= (const GF2 &x) {
        return *this = *this - x;
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> &GF2<mod, N>::operator *= (const GF2 &x) {
        return *this = *this * x;
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> &GF2<mod, N>::operator /= (const GF2 &x) {
        return *this = *this / x;
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> GF2<mod, N>::operator + (const GF2 &x) const {
        return plus (Value, x.Value);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> GF2<mod, N>::operator - (const GF2 &x) const {
        return minus (Value, x.Value);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> GF2<mod, N>::operator * (const GF2 &x) const {
        return times (Value, x.Value);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> GF2<mod, N>::operator - () const {
        return negate (Value);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> GF2<mod, N>::operator ~ () const {
        return inverse (Value);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> GF2<mod, N>::operator / (const GF2 &x) const {
        return divide (Value, x.Value);
    }

    template <auto mod, Natural N>
    constexpr GF2<mod, N> GF2<mod, N>::operator () (const GF2 &x) const {
        return compose (Value, x.Value);
    }

    template <auto mod, Natural N>
    constexpr N GF2<mod, N>::divide (const N &a, const N &b) {
        return times (a, inverse (b));
    }

    template <auto mod, Natural N>
    N &GF2<mod, N>::modulus () {
        static N M = convert<N> (mod);
        return M;
    }

    template <auto mod, Natural N>
    constexpr N GF2<mod, N>::reduce (const N &v) {
        auto x = v;

        if consteval {
            N m = convert<N> (mod);

            while (x) {
                auto deg = degree (x);
                if (deg < Degree) return x;

                x ^= m << (deg - Degree);
            }
        } else {
            N &m = modulus ();

            while (x) {
                auto deg = degree (x);
                if (deg < Degree) return x;

                x ^= m << (deg - Degree);
            }
        }

        return x;
    }

    template <auto mod, Natural N>
    constexpr N GF2<mod, N>::compose (const N &v, const N &x) {
        N result = 0;

        for (unsigned i = Degree; i-- > 0;)
        {
            result *= x;

            if (v & (N (1) << i))
                result += 1;
        }

        return result;
    }

    template <auto mod, Natural N>
    constexpr N GF2<mod, N>::times (const N &a, const N &b)
    {
        static constexpr N top_bit = N (1) << (degree (mod) - 1);

        N result = 0;
        N x = a;
        N y = b;

        while (y) {
            if (y & 1) result ^= x;

            y >>= 1;

            bool carry = (x & top_bit) != 0;

            x <<= 1;

            if (carry) x ^= mod;
        }

        return result;
    }

    template <auto mod, Natural N>
    constexpr N GF2<mod, N>::inverse (const N &v)
    {
        if (v == 0)
            throw exception ("inverse of zero");

        N exponent = (N (1) << Degree) - 2;

        N result = 1;
        N base = reduce (v);

        while (exponent) {
            if (exponent & 1)
                result = times (result, base);

            base = times (base, base);

            exponent >>= 1;
        }

        return result;
    }

}
