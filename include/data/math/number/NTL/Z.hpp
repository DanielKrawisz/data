// Copyright (c) 2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/arithmetic/negativity.hpp>
#include <data/arithmetic.hpp>

#include <data/math/power.hpp>

#include <NTL/Z.hpp>

namespace data::math::number {
    struct Z final {

        Z () : Value {} {}

        template <std::integral I> Z (I u): Value {NTL::conv<NTL::ZZ> (u)} {}

        template <data::endian Order, class T, size_type n_bits, alignment Align>
        Z (endian_arithmetic<Order, T, n_bits, Align> &u): Value {NTL::conv<NTL::ZZ> (u)} {}

        static Z read (string_view x);

        Z (const char *u): Z {read (string_view {u, std::strlen (u)})} {}

        Z (const dec_int &u): Value {NTL::conv<NTL::ZZ> (u)} {}
        Z (const dec_uint &u): Value {NTL::conv<NTL::ZZ> (u)} {}
        template <negativity n, hex_case zz> Z (const hex::integer<n, zz> &u): Value {NTL::conv<NTL::ZZ> (u)} {}
        Z (const base58_uint &u): Value {NTL::conv<NTL::ZZ> (u)} {}

        template <endian r, negativity c, Word word>
        explicit Z (const Z_bytes<r, c, word> &u): Value {NTL::conv<NTL::ZZ> (u)} {}

        template <bool is_signed, endian r, size_type size, Word word>
        explicit Z (const bounded<is_signed, r, size, word> &u): Value {NTL::conv<NTL::ZZ> (u)} {}

        template <std::integral I>
        explicit operator I () const {
            if (*this > numeric_limits<I>::max ()) throw exception {} << "too high";

            if constexpr (std::unsigned_integral<I>) {
                if (is_negative (*this)) throw exception {} << "try to convert value " << *this << " to unsigned type";
            } else if (*this < numeric_limits<I>::min ()) throw exception {} << "too low";

            return NTL::conv<I> (Value);
        }

        explicit operator double () const {
            return NTL::conv<double> (Value);
        }

        explicit operator dec_int () const {
            return NTL::conv<dec_int> (Value);
        }

        template <data::endian Order, class T, size_type n_bits, alignment Align>
        explicit Z (const endian_arithmetic<Order, T, n_bits, Align> &x): Value {NTL::conv<NTL::ZZ> (x)} {}

        template <data::endian Order, class T, size_type n_bits, alignment Align>
        explicit operator endian_arithmetic<Order, T, n_bits, Align> () const {
            return NTL::conv<endian_arithmetic<Order, T, n_bits, Align>> (Value);
        }

        template <endian r, negativity c, Word word>
        explicit operator Z_bytes<r, c, word> () const {
            return NTL::conv<Z_bytes<r, c, word>> (Value);
        }

        template <bool is_signed, endian r, size_type size, Word word>
        explicit operator bounded<is_signed, r, size, word> () const;

        template <hex_case zz> explicit operator hex::int2<zz> () const {
            return encoding::hexidecimal::write<zz> (Z_bytes<endian::little, negativity::twos, byte> (*this));
        }

        template <hex_case zz> explicit operator hex::intBC<zz> () const {
            return encoding::hexidecimal::write<zz> (Z_bytes<endian::little, negativity::BC, byte> (*this));
        }

        explicit operator bool ();

        explicit Z (const NTL::ZZ &z): Value {z} {}
        explicit Z (NTL::ZZ &&z): Value {z} {}

        NTL::ZZ Value;
    };

    // implementation of naturals given an implementation of integers.
    struct N {

        N () : Value {} {}

        template <std::integral I> N (I u): Value {NTL::conv<NTL::ZZ> (u)} {
            if (u < 0) throw exception {} << "cannot instantiate N with negative number " << u;
        }

        template <bool is_signed, data::endian r, size_type size>
        N (endian_integral<is_signed, r, size> &u): Value {NTL::conv<NTL::ZZ> (u)} {
            if (u < 0) throw exception {} << "cannot instantiate N with negative number " << u;
        }

        explicit N (const Z &z) : Value {z.Value} {
            if (Value < 0) throw exception {} << "cannot instantiate N with negative number " << Value;
        }

        explicit N (Z &&z) : Value {z.Value} {
            if (Value < 0) throw exception {} << "cannot instantiate N with negative number " << Value;
        }

        N (const char *u): N {read (string_view {u, std::strlen (u)})} {}

        static N read (string_view);
        N (const dec_uint &u): Value {NTL::conv<NTL::ZZ> (u)} {}
        template <hex_case zz> N (const hex::uint<zz> &u): Value {NTL::conv<NTL::ZZ> (u)} {}
        N (const base58_uint &u): Value {NTL::conv<NTL::ZZ> (u)} {}

        template <endian r, Word word>
        explicit N (const N_bytes<r, word> &n) : Value {NTL::conv<NTL::ZZ> (n)} {}

        template <bool is_signed, endian r, size_type size, Word word>
        explicit N (const bounded<is_signed, r, size, word> &u): Value {NTL::conv<NTL::ZZ> (u)} {
            if (is_negative (u)) throw exception {} << "cannot instantiate N with negative number " << Value;
        }

        operator Z () const {
            return Z (Value);
        }

        bool valid () const {
            return Value >= 0;
        }

        template <std::integral I>
        explicit operator I () const {
            if (*this > numeric_limits<I>::max ()) throw exception {} << "out of bounds";
            return NTL::conv<I> (Value);
        }

        explicit operator double () const {
            return NTL::conv<double> (Value);
        }

        explicit operator dec_uint () const {
            return NTL::conv<dec_uint> (Value);
        }

        explicit operator dec_int () const {
            return NTL::conv<dec_int> (Value);
        }

        template <negativity n, hex_case zz> explicit operator hex::integer<n, zz> () const {
            return encoding::hexidecimal::write<zz> (Z_bytes<endian::little, n, byte> (*this));
        }

        template <data::endian Order, class T, size_type n_bits, alignment Align>
        explicit N (const endian_arithmetic<Order, T, n_bits, Align> &x): Value {NTL::conv<NTL::ZZ> (x)} {}

        template <data::endian Order, class T, size_type n_bits, alignment Align>
        explicit operator endian_arithmetic<Order, T, n_bits, Align> () const {
            return NTL::conv<endian_arithmetic<Order, T, n_bits, Align>> (Value);
        }

        template <endian r, negativity c, Word word>
        explicit operator Z_bytes<r, c, word> () const {
            return NTL::conv<Z_bytes<r, c, word>> (Value);
        }

        template <bool u, endian r, size_type size, Word word>
        explicit operator bounded<u, r, size, word> () const;

        explicit operator bool ();

        explicit N (const NTL::ZZ &z): Value {z} {}
        explicit N (NTL::ZZ &&z): Value {z} {}
        NTL::ZZ Value;
    };
}

// TODO we need to fill these in. Right now we are using defaults.
namespace data::math::def {

    template <> struct sign<N> {
        math::sign operator () (const N &);
    };

    template <> struct sign<Z> {
        math::sign operator () (const Z &);
    };

    template <> struct square<N> {
        N operator () (const N &);
    };

    template <> struct square<Z> {
        Z operator () (const Z &);
    };

    template <> struct negate_mod<N> {
        N operator () (const N &, const nonzero<N> &);
    };

    template <> struct negate_mod<Z, N> {
        N operator () (const Z &, const nonzero<N> &);
    };

    template <> struct invert_mod<N> {
        maybe<N> operator () (const N &, const nonzero<N> &);
    };

    template <> struct invert_mod<Z, N> {
        maybe<N> operator () (const Z &, const nonzero<N> &);
    };

    template <> struct GCD<N, Z> {
        N operator () (const Z &, const Z &);
        N operator () (const N &, const N &);
    };

    template <> struct GCD<Z, Z> {
        Z operator () (const Z &, const Z &);
    };

    template <> struct divides<Z> {
        bool operator () (const Z &a, const nonzero<Z> &b);
    };

    template <> struct divides<N> {
        bool operator () (const N &a, const nonzero<N> &b);
    };

    template <> struct plus_mod<N> {
        N operator () (const N &, const N &, const nonzero<N> &);
    };

    template <> struct plus_mod<Z, Z, N> {
        N operator () (const Z &, const Z &, const nonzero<N> &);
    };

    template <> struct minus_mod<N> {
        N operator () (const N &, const N &, const nonzero<N> &);
    };

    template <> struct minus_mod<Z, Z, N> {
        N operator () (const Z &, const Z &, const nonzero<N> &);
    };

    template <> struct times_mod<N> {
        N operator () (const N &, const N &, const nonzero<N> &);
    };

    template <> struct times_mod<Z, Z, N> {
        N operator () (const Z &, const Z &, const nonzero<N> &);
    };

    template <> struct convert<N, base58_uint> {
        N operator () (const base58_uint &) const;
    };

    template <> struct convert<Z, base58_uint> {
        Z operator () (const base58_uint &) const;
    };

    template <> struct convert<base58_uint, Z> {
        base58_uint operator () (const Z &) const;
    };

    template <> struct size_in_base<base58_uint, 2> {
        size_type operator () (const base58_uint &);
    };

    template <> struct invert_mod<base58_uint, base58_uint> {
        maybe<base58_uint> operator () (const base58_uint &, const nonzero<base58_uint> &);
    };
/*

    template <typename A, typename Mod = A> struct mul_2_mod;

    template <typename A> struct divides;*/
}

namespace data::math::number {

    // pre increment
    N inline &operator ++ (N &a) {
        ++a.Value;
        return a;
    }

    N inline &operator -- (N &a) {
        if (a != 0) --a.Value;
        return a;
    }

    Z inline &operator ++ (Z &a) {
        ++a.Value;
        return a;
    }

    Z inline &operator -- (Z &a) {
        --a.Value;
        return a;
    }

    // post increment
    N inline operator ++ (N &a, int) {
        auto b = a;
        ++a;
        return b;
    }

    N inline operator -- (N &a, int) {
        if (a == 0) return a;
        auto b = a;
        --a;
        return b;
    }

    Z inline operator ++ (Z &n, int) {
        Z z = n;
        ++ (n);
        return z;
    }

    Z inline operator -- (Z &n, int) {
        Z z = n;
        ++ (n);
        return z;
    }

    nonzero<N> inline increment<N>::operator () (const N &n) {
        return nonzero<N> {n + 1u};
    }

    Z inline increment<Z>::operator () (const Z &z) {
        return z + 1;
    }

    Z inline decrement<Z>::operator () (const Z &z) {
        return z - 1;
    }

    N inline decrement<N>::operator () (const nonzero<N> &n) {
        return n.Value - 1u;
    }

    N inline decrement<N>::operator () (const N &n) {
        if (n == 0) return 0;
        return n - 1u;
    }

    bool inline operator == (const Z &a, const Z &b) {
        return a.Value == b.Value;
    }

    bool inline operator == (const N &a, const N &b) {
        return a.Value == b.Value;
    }

    Z inline operator - (const N &a) {
        return Z (-a.Value);
    }

    Z inline operator - (const Z &a) {
        return Z (-a.Value);
    }

    Z inline operator + (const Z &a, const Z &b) {
        return Z (a.Value + b.Value);
    }

    Z inline operator - (const Z &a, const Z &b) {
        return Z (a.Value - b.Value);
    }

    Z inline operator * (const Z &a, const Z &b) {
        return Z (a.Value * b.Value);
    }

    N inline operator + (const N &a, const N &b) {
        return N (a.Value + b.Value);
    }

    N inline operator - (const N &a, const N &b) {
        if (a.Value <= b.Value) return N ();
        return N (a.Value - b.Value);
    }

    N inline operator * (const N &a, const N &b) {
        return N (a.Value * b.Value);
    }

    Z inline &operator += (Z &a, const Z &b) {
        a.Value += b.Value;
        return a;
    }

    Z inline &operator -= (Z &a, const Z &b) {
        a.Value -= b.Value;
        return a;
    }

    Z inline &operator *= (Z &a, const Z &b) {
        a.Value *= b.Value;
        return a;
    }

    N inline &operator += (N &a, const N &b) {
        a.Value += b.Value;
        return a;
    }

    N inline &operator -= (N &a, const N &b) {
        if (a.Value <= b.Value) a = N ();
        else a.Value -= b.Value;
        return a;
    }

    N inline &operator *= (N &a, const N &b) {
        a.Value *= b.Value;
        return a;
    }

    Z inline operator / (const Z &a, const Z &b) {
        return def::divmod<Z, Z> {} (a, nonzero {b}).Quotient;
    }

    N inline operator / (const N &a, const N &b) {
        return def::divmod<N, N> {} (a, nonzero {b}).Quotient;
    }

    Z inline operator % (const Z &a, const Z &b) {
        if (b == 0) throw division_by_zero {};
        return def::divmod<Z, Z> {} (a, nonzero {b}).Remainder;
    }

    N inline operator % (const Z &a, const N &b) {
        if (b == 0) throw division_by_zero {};
        return def::divmod<Z, N> {} (a, nonzero {b}).Remainder;
    }

    N inline operator % (const N &a, const N &b) {
        if (b == 0) throw division_by_zero {};
        return def::divmod<N, N> {} (a, nonzero {b}).Remainder;
    }

    Z inline &operator /= (Z &a, const Z &b) {
        a.Value = def::divmod<Z, Z> {} (a, nonzero {b}).Quotient.Value;
        return a;
    }

    N inline &operator %= (N &a, const N &b) {
        if (b == 0) throw division_by_zero {};
        a.Value = data::divmod (a, nonzero {b}).Remainder.Value;
        return a;
    }

    Z inline &operator %= (Z &a, const Z &b) {
        if (b == 0) throw division_by_zero {};
        a.Value = data::divmod (a, nonzero {b}).Remainder.Value;
        return a;
    }

    uint64 inline operator % (const Z &x, uint64 u) {
        return uint64 (x / N (u));
    }

    uint64 inline operator % (const N &x, uint64 u) {
        return uint64 (x / N (u));
    }

    Z inline operator << (const Z &z, int x) {
        return Z (z.Value << x);
    }

    Z inline operator >> (const Z &z, int x) {
        if (is_negative (z)) return ~Z ((~z).Value >> x);
        return Z (z.Value >> x);
    }

    N inline operator << (const N &z, int x) {
        return N (z.Value << x);
    }

    N inline operator >> (const N &z, int x) {
        return N (z.Value >> x);
    }

    Z inline &operator <<= (Z &z, int x) {
        z.Value <<= x;
        return z;
    }

    Z inline &operator >>= (Z &z, int x) {
        z.Value >>= x;
        return z;
    }

    N inline &operator <<= (N &z, int x) {
        z.Value <<= x;
        return z;
    }

    N inline &operator >>= (N &z, int x) {
        z.Value >>= x;
        return z;
    }

    template <bool is_signed, endian r, size_type size, Word word>
    inline Z::operator bounded<is_signed, r, size, word> () const {
        return NTL::conv<bounded<is_signed, r, size, word>> (Value);
    }

    template <bool u, endian r, size_type size, Word word>
    inline N::operator bounded<u, r, size, word> () const {
        return NTL::conv<bounded<u, r, size, word>> (Value);
    }

    // TODO For operations involving std::integral, NTL has many
    // built-in operations defined with ZZ and long. Thus, we
    // would need special cases for long long and unsigned long,
    // but for other cases we would not need to promote to N or
    // Z to perform these operations.
    template <std::integral I> bool inline operator == (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return a.Value == long (b);
        else if constexpr (std::signed_integral<I>) {
            if (b < 0) return false;
            return a == N (std::make_unsigned_t<I> (b));
        } else return a == N (b);
    }

    template <std::integral I> bool inline operator == (const Z &a, I b) {
        if constexpr (NTL::Compatible<I>) return a.Value == long (b);
        else return a == Z (b);
    }

    template <std::integral I> std::strong_ordering inline operator <=> (const N &a, I b) {
        if constexpr (std::signed_integral<I>) {
            if (b < 0) return std::strong_ordering::greater;
            return a <=> N (std::make_unsigned_t<I> (b));
        } else return a <=> N (b);
    }

    template <std::integral I> std::strong_ordering inline operator <=> (const Z &a, I b) {
        return a <=> Z (b);
    }

    template <bool is_signed, endian r, size_type size, Word word>
    std::strong_ordering operator <=> (const Z &a, const bounded<is_signed, r, size, word> &b) {
        return a <=> Z (b);
    }

    template <bool is_signed, endian r, size_type size, Word word>
    std::strong_ordering operator <=> (const N &a, const bounded<is_signed, r, size, word> &b) {
        return a <=> N (b);
    }

    template <endian r, negativity neg, Word word>
    std::strong_ordering inline operator <=> (const Z &a, const Z_bytes<r, neg, word> &b) {
        return a <=> Z (b);
    }

    template <endian r, Word word>
    std::strong_ordering inline operator <=> (const N &a, const N_bytes<r, word> &b) {
        return a <=> N (b);
    }

    template <std::integral I> Z inline operator + (const Z &a, I b) {
        if constexpr (NTL::Compatible<I>) return Z (a.Value + long (b));
        else return a + Z (b);
    }

    template <std::integral I> Z inline operator - (const Z &a, I b) {
        if constexpr (NTL::Compatible<I>) return Z (a.Value - long (b));
        else return a - Z (b);
    }

    template <std::integral I> Z inline operator * (const Z &a, I b) {
        if constexpr (NTL::Compatible<I>) return Z (a.Value * long (b));
        else return a * Z (b);
    }

    template <std::signed_integral I> Z inline operator + (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return Z (a.Value + long (b));
        else return a + Z (b);
    }

    template <std::signed_integral I> Z inline operator - (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return Z (a.Value - long (b));
        else return a - Z (b);
    }

    template <std::signed_integral I> Z inline operator * (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return Z (a.Value * long (b));
        else return a * Z (b);
    }

    template <std::unsigned_integral I> N inline operator + (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return N (a.Value + long (b));
        else return a + N (b);
    }

    template <std::unsigned_integral I> N inline operator - (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return N (a.Value - long (b));
        else return a - N (b);
    }

    template <std::unsigned_integral I> N inline operator * (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return N (a.Value * long (b));
        else return a * N (b);
    }

    Z inline operator ~ (const N &x) {
        return Z (-x.Value - 1);
    }

    Z inline operator ~ (const Z &x) {
        return Z (-x.Value - 1);
    }

    N inline operator | (const N &a, const N &b) {
        return N (a.Value | b.Value);
    }

    N inline operator & (const N &a, const N &b) {
        return N (a.Value & b.Value);
    }

    N inline operator ^ (const N &a, const N &b) {
        return N (a.Value ^ b.Value);
    }

    template <std::unsigned_integral I> N inline operator ^ (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return N (a.Value ^ long (b));
        else return a ^ N (b);
    }

    template <std::unsigned_integral I> N inline operator & (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return N (a.Value & long (b));
        else return a & N (b);
    }

    template <std::unsigned_integral I> N inline operator | (const N &a, I b) {
        if constexpr (NTL::Compatible<I>) return N (a.Value | long (b));
        else return a | N (b);
    }

    Z inline &operator &= (Z &a, const Z &b) {
        return a = a & b;
    }

    Z inline &operator |= (Z &a, const Z &b) {
        return a = a | b;
    }

    Z inline &operator ^= (Z &a, const Z &b) {
        return a = a ^ b;
    }

    N inline &operator &= (N &a, const N &b) {
        return a = a & b;
    }

    N inline &operator |= (N &a, const N &b) {
        return a = a | b;
    }

    N inline &operator ^= (N &a, const N &b) {
        return a = a ^ b;
    }

    template <std::unsigned_integral I> N inline &operator &= (N &a, I b) {
        return a = a & N (b);
    }

    template <std::unsigned_integral I> N inline &operator |= (N &a, I b) {
        return a = a | N (b);
    }

    template <std::unsigned_integral I> N inline &operator ^= (N &a, I b) {
        return a = a ^ N (b);
    }

    template <std::integral I> Z inline &operator &= (Z &a, I b) {
        return a = a & Z (b);
    }

    template <std::integral I> Z inline &operator |= (Z &a, I b) {
        return a = a | Z (b);
    }

    template <std::integral I> Z inline &operator ^= (Z &a, I b) {
        return a = a ^ Z (b);
    }

    template <std::unsigned_integral I> N inline &operator += (N &a, I b) {
        if constexpr (NTL::Compatible<I>) a.Value += long (b);
        else a.Value += N (b).Value;
        return a;
    }

    template <std::unsigned_integral I> N inline &operator -= (N &a, I b) {
        if constexpr (NTL::Compatible<I>) a.Value -= long (b);
        else a.Value -= N (b).Value;
        return a;
    }

    template <std::unsigned_integral I> N inline &operator *= (N &a, I b) {
        if constexpr (NTL::Compatible<I>) a.Value *= long (b);
        else a.Value *= N (b).Value;
        return a;
    }

    template <std::unsigned_integral I> N inline &operator /= (N &a, I b) {
        if constexpr (NTL::Compatible<I>) a.Value /= long (b);
        else a.Value /= N (b).Value;
        return a;
    }

    template <std::unsigned_integral I> N inline &operator %= (N &a, I b) {
        a.Value %= N (b).Value;
        return a;
    }

    template <std::integral I> Z inline &operator += (Z &a, I b) {
        if constexpr (NTL::Compatible<I>) a.Value += long (b);
        else a.Value += Z (b).Value;
        return a;
    }

    template <std::integral I> Z inline &operator -= (Z &a, I b) {
        if constexpr (NTL::Compatible<I>) a.Value -= long (b);
        else a.Value -= Z (b).Value;
        return a;
    }

    template <std::integral I> Z inline &operator *= (Z &a, I b) {
        if constexpr (NTL::Compatible<I>) a.Value *= long (b);
        else a.Value *= Z (b).Value;
        return a;
    }

    template <std::integral I> Z inline &operator /= (Z &a, I b) {
        if constexpr (NTL::Compatible<I>) a.Value /= long (b);
        else {
            a.Value /= Z (b).Value;
            if (b < 0) a.Value--;
        }
        return a;
    }

    template <std::integral I> Z inline operator / (const Z &a, I b) {
        if constexpr (NTL::Compatible<I> && std::unsigned_integral<I>)
            return Z (a.Value / long (b));
        else return a / Z (b);
    }

    template <std::unsigned_integral I> N inline operator / (const N &a, I b) {
        if constexpr (NTL::Compatible<I>)
            return N (a.Value / long (b));
        else return a / N (b);
    }

    template <std::signed_integral I> Z inline operator / (const N &a, I b) {
        if constexpr (NTL::Compatible<I>)
            return Z (a.Value / long (b));
        else return Z (a) / Z (b);
    }

    template <std::integral I> I inline operator % (const Z &a, I b) {
        if (b == 0) throw division_by_zero {};
        if constexpr (NTL::Compatible<I>)
            return I (N (a.Value % long (abs (b))));
        else return I (a % N (abs (b)));
    }

    template <std::integral I> I inline operator % (const N &a, I b) {
        if (b == 0) throw division_by_zero {};
        if constexpr (NTL::Compatible<I>)
            return I (N (a.Value % long (b)));
        else return I (a % N (abs (b)));
    }

}

namespace data::math::def {

    N inline abs<Z>::operator () (const Z &n) {
        return N (NTL::abs (n.Value));
    }

    N inline abs<N>::operator () (const N &n) {
        return N (NTL::abs (n.Value));
    }

    division<N, N> inline divmod<N, N>::operator () (const N &a, const nonzero<N> &b) {
        division<N, N> result {};
        if (b.Value == 0) throw math::division_by_zero {};
        NTL::DivRem (result.Quotient.Value, result.Remainder.Value, a.Value, b.Value.Value);
        return result;
    }

    division<Z, N> inline divmod<Z, N>::operator () (const Z &a, const nonzero<N> &b) {
        division<Z, N> result {};
        if (b.Value == 0) throw math::division_by_zero {};
        NTL::DivRem (result.Quotient.Value, result.Remainder.Value, a.Value, b.Value.Value);
        return result;
    }

    N inline div_2_pow<N>::operator () (const N &a, uint32 exp) {
        return a >> exp;
    }

    Z inline div_2_pow<Z>::operator () (const Z &a, uint32 exp) {
        return a >> exp;
    }

    N inline mod_2<N>::operator () (const N &a) {
        return NTL::IsOdd (a.Value) ? N (1): N ();
    }

    N inline mod_2<Z>::operator () (const Z &a) {
        return NTL::IsOdd (a.Value) ? N (1): N ();
    }

    template <GroupNumber Exp>
    N inline pow<N, Exp>::operator () (const N &x, const Exp &y) {
        if constexpr (NTL::Compatible<Exp>)
            return N (NTL::power (x.Value, long (y)));
        else return math::binary_accumulate_pow (x, y);
    }

    template <GroupNumber Exp>
    Z inline pow<Z, Exp>::operator () (const Z &x, const Exp &y) {
        if constexpr (NTL::Compatible<Exp>)
            return Z (NTL::power (x.Value, long (y)));
        else return math::binary_accumulate_pow (x, y);
    }

    template <GroupNumber Exp>
    N inline pow_mod<N, Exp, N>::operator () (const N &x, const Exp &y, const nonzero<N> &z) {
        if constexpr (Same<Exp, Z> || Same<Exp, N>)
            return N (NTL::pow_mod (x.Value, y.Value, z.Value.Value));
        else return math::binary_accumulate_pow_mod (x, y, z);
    }

    template <GroupNumber Exp>
    N inline pow_mod<Z, Exp, N>::operator () (const Z &x, const Exp &y, const nonzero<N> &z) {
        if constexpr (Same<Exp, Z> || Same<Exp, N>)
            return N (NTL::pow_mod (x.Value, y.Value, z.Value.Value));
        else return math::binary_accumulate_pow_mod (x, y, z);
    }

    N inline bit_xor<N>::operator () (const N &a, const N &b) {
        return a ^ b;
    }

    Z inline bit_xor<Z>::operator () (const Z &a, const Z &b) {
        return a ^ b;
    }

    Z inline times<Z>::operator () (const Z &a, const Z &b) {
        return a * b;
    }

    nonzero<Z> inline times<Z>::operator () (const nonzero<Z> &a, const nonzero<Z> &b) {
        return nonzero {a.Value * b.Value};
    }

    N inline square<N>::operator () (const N &n) {
        return N (NTL::sqr (n.Value));
    }

    Z inline square<Z>::operator () (const Z &z) {
        return Z (NTL::sqr (z.Value));
    }

    N inline GCD<N, Z>::operator () (const Z &a, const Z &b) {
        return N (NTL::GCD (a.Value, b.Value));
    }

    N inline GCD<N, Z>::operator () (const N &a, const N &b) {
        return N (NTL::GCD (a.Value, b.Value));
    }

    bool inline divides<Z>::operator () (const Z &a, const nonzero<Z> &b) {
        return NTL::divide (a.Value, b.Value.Value);
    }

    bool inline divides<N>::operator () (const N &a, const nonzero<N> &b) {
        return NTL::divide (a.Value, b.Value.Value);
    }

    template <std::integral I>
    N inline convert<N, I>::operator () (I u) const {
        return N (u);
    }

    template <endian r, negativity neg, Word word>
    N convert<N, number::Z_bytes<r, neg, word>>::operator () (const number::Z_bytes<r, neg, word> &z) const {
        if constexpr (neg == negativity::nones) {
            return N (z);
        } else {
            if (data::is_negative (z)) throw exception {} << "cannot convert negative value " << z << " to unsigned type N";
            return N {NTL::conv<NTL::ZZ> (z)};
        }
    }

    Z inline convert<Z, N>::operator () (const N &n) const {
        return Z (n);
    }

    N inline convert<N, Z>::operator () (const Z &n) const {
        return N (n);
    }

    template <std::integral I>
    Z inline convert<Z, I>::operator () (I i) const {
        return Z (i);
    }

    template <std::integral I>
    I inline convert<I, N>::operator () (const N &n) const {
        return I (n);
    }

    template <std::integral I>
    I inline convert<I, Z>::operator () (const Z &n) const {
        return I (n);
    }

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    N inline convert<N, endian_arithmetic<Order, T, n_bits, Align>>::operator ()
    (const endian_arithmetic<Order, T, n_bits, Align> &u) const {
        return N (u);
    }

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    Z inline convert<Z, endian_arithmetic<Order, T, n_bits, Align>>::operator ()
    (const endian_arithmetic<Order, T, n_bits, Align> &i) const {
        return Z (i);
    }

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    endian_arithmetic<Order, T, n_bits, Align> inline
    convert<endian_arithmetic<Order, T, n_bits, Align>, N>::operator () (const N &n) const {
        return endian_arithmetic<Order, T, n_bits, Align> (n);
    }

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    endian_arithmetic<Order, T, n_bits, Align> inline
    convert<endian_arithmetic<Order, T, n_bits, Align>, Z>::operator () (const Z &n) const {
        return endian_arithmetic<Order, T, n_bits, Align> (n);
    }

    template <endian r, negativity c, Word word>
    Z inline convert<Z, number::Z_bytes<r, c, word>>::operator () (const number::Z_bytes<r, c, word> &z) const {
        return Z (z);
    }

    template <bool is_signed, endian r, size_type size, Word word>
    number::bounded<is_signed, r, size, word> inline
    convert<number::bounded<is_signed, r, size, word>, Z>::operator () (const Z &z) const {
        return number::bounded<is_signed, r, size, word> (z);
    }

    template <bool is_signed, endian r, size_type size, Word word>
    Z inline convert<Z, number::bounded<is_signed, r, size, word>>::operator ()
    (const number::bounded<is_signed, r, size, word> &n) const {
        return Z (n);
    }

    template <bool is_signed, endian r, size_type size, Word word>
    number::bounded<is_signed, r, size, word> inline
    convert<number::bounded<is_signed, r, size, word>, N>::operator () (const N &n) const {
        return number::bounded<is_signed, r, size, word> (n);
    }

    template <bool is_signed, endian r, size_type size, Word word>
    N inline convert<N, number::bounded<is_signed, r, size, word>>::operator ()
    (const number::bounded<is_signed, r, size, word> &n) const {
        return N (n);
    }

    N inline convert<N, dec_uint>::operator () (const dec_uint &u) const {
        return N (u);
    }

    template <hex_case zz>
    N inline convert<N, hex::uint<zz>>::operator () (const hex::uint<zz> &u) const {
        return N (u);
    }

    Z inline convert<Z, dec_int>::operator () (const dec_int &u) const {
        return Z (u);
    }

    Z inline convert<Z, dec_uint>::operator () (const dec_int &u) const {
        return Z (u);
    }

    template <negativity neg, hex_case zz>
    Z inline convert<Z, hex::integer<neg, zz>>::operator () (const hex::integer<neg, zz> &u) const {
        return Z (u);
    }

    N inline convert<N, base58_uint>::operator () (const base58_uint &n) const {
        return N (n);
    }

    Z inline convert<Z, base58_uint>::operator () (const base58_uint &u) const {
        Z z;
        z.Value = NTL::conv<NTL::ZZ> (u);
        return z;
    }

    base58_uint inline convert<base58_uint, Z>::operator () (const Z &z) const {
        return NTL::conv<base58_uint> (z.Value);
    }

    template <negativity neg, hex_case zz>
    hex::integer<neg, zz> inline convert<hex::integer<neg, zz>, Z>::operator () (const Z &z) const {
        return NTL::conv<hex::integer<neg, zz>> (z.Value);
    }

    dec_uint inline convert<dec_uint, Z>::operator () (const Z &z) const {
        return NTL::conv<dec_uint> (z.Value);
    }

    dec_int inline convert<dec_int, Z>::operator () (const Z &z) const {
        return dec_int (z);
    }

    template <endian r, negativity neg, Word word>
    number::Z_bytes<r, neg, word> inline convert<number::Z_bytes<r, neg, word>, Z>::operator () (const Z &z) const {
        return number::Z_bytes<r, neg, word> (z);
    }

    template <endian r, negativity neg, Word word>
    number::Z_bytes<r, neg, word> inline convert<number::Z_bytes<r, neg, word>, N>::operator () (const N &z) const {
        return number::Z_bytes<r, neg, word> (z);
    };

    size_type inline size_in_base<N, 2>::operator () (const N &n) {
        return NTL::NumBits (n.Value);
    }

    size_type inline size_in_base<Z, 2>::operator () (const Z &n) {
        return NTL::bit_width (n.Value);
    }

    size_type inline size_in_base<base58_uint, 2>::operator () (const base58_uint &u) {
        return data::bit_width (N (u));
    }

    maybe<base58_uint> inline invert_mod<base58_uint, base58_uint>::operator () (const base58_uint &a, const nonzero<base58_uint> &b) {
        return maybe<base58_uint> (invert_mod<Z, N> {} (Z (a), nonzero {N (b.Value)}));
    }

    N inline negate_mod<N>::operator () (const N &a, const nonzero<N> &b) {
        return N {-a.Value % b.Value.Value};
    }

    N inline negate_mod<Z, N>::operator () (const Z &a, const nonzero<N> &b) {
        return N {-a.Value % b.Value.Value};
    }

}

namespace data::encoding::decimal {
    std::ostream inline &write (std::ostream &o, const math::number::N &n) {
        return o << n.Value;
    }
}

namespace data::encoding::signed_decimal {
    std::ostream inline &write (std::ostream &o, const math::number::Z &n) {
        return o << n.Value;
    }
}

namespace data::encoding::hexidecimal {

    std::ostream inline &write (std::ostream &o, const math::number::N &n, hex::letter_case x) {
        auto nb = math::N_bytes<endian::big, byte> (n);
        return write<endian::big, byte> (o, static_cast<const oriented<endian::big, byte> &> (nb), x);
    }

    template <hex_case zz, negativity n>
    integer<n, zz> write (const Z &x) {
        std::stringstream ss;
        if constexpr (zz == hex_case::lower)
            write (ss, x, hex::letter_case::lower, n);
        else
            write (ss, x, hex::letter_case::upper, n);

        return integer<n, zz> {ss.str ()};
    }

    template <hex_case zz>
    integer<negativity::nones, zz> write (const N &x) {
        std::stringstream ss;
        if constexpr (zz == hex_case::lower)
            write (ss, x, hex::letter_case::lower);
        else
            write (ss, x, hex::letter_case::upper);

        return integer<negativity::nones, zz> {ss.str ()};
    }
}
