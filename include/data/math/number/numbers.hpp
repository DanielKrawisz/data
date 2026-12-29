// Copyright (c) 2019-2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/arithmetic/negativity.hpp>

#include <data/math/group.hpp>

#include <data/encoding/hex.hpp>

#include <data/complex.hpp>

#include <data/divmod.hpp>

#include <data/arithmetic.hpp>

// this file contains declarations for our number types. We have
// fixed-size numbers that resemble large built-in integral types,
// as well as unbounded big numbers both signed and unsigned.

// Basic number types.
namespace data::math::number {

    // bounded numbers that resemble built-in types, only bigger.
    // satisfies range<word> and integral.
    template <bool u, endian, size_type size, Word word = byte> struct bounded;

    // an implementation of the natural numbers that is
    // encoded as a big or little endian sequence of bytes.
    // template <endian, Word = byte> struct N_bytes;

    // similar implementation of the integers. We have two's complement
    // and the sign-and-magnetude system used in Bitcoin. N_bytes works
    // as the absolute value of the two's complement types. Bitcoin numbers
    // work as their own number system without a type for the naturals.
    template <endian, negativity, Word = byte> struct Z_bytes;

    struct N;
    struct Z;

}

namespace data::math {

    template <endian r, Word word = byte>
    using N_bytes = number::Z_bytes<r, negativity::nones, word>;

    template <endian r, Word word = byte>
    using Z_bytes = number::Z_bytes<r, negativity::twos, word>;

    template <endian r, Word word = byte>
    using Z_bytes_BC = number::Z_bytes<r, negativity::BC, word>;

    // satisfies UnsignedIntegral
    template <endian r, size_type x, Word word = byte>
    using ubound = number::bounded<false, r, x, word>;

    // satisfies SignedIntegral
    template <endian r, size_type x, Word word = byte>
    using bound = number::bounded<true, r, x, word>;

    template <size_type size, Word word = byte>
    using ubound_little = typename number::bounded<false, endian::little, size, word>;

    template <size_type size, Word word = byte>
    using ubound_big = typename number::bounded<false, endian::big, size, word>;

    template <size_type size, Word word = byte>
    using bound_little = typename number::bounded<true, endian::little, size, word>;

    template <size_type size, Word word = byte>
    using bound_big = typename number::bounded<true, endian::big, size, word>;

}

// alternate names.
namespace data {
    using Z = math::number::Z;
    using N = math::number::N;

    using N_bytes_little = math::N_bytes<endian::little, byte>;

    using N_bytes_big = math::N_bytes<endian::big, byte>;

    using Z_bytes_little = math::Z_bytes<endian::little, byte>;

    using Z_bytes_big = math::Z_bytes<endian::big, byte>;

    using Z_bytes_BC_little = math::Z_bytes_BC<endian::little, byte>;

    using Z_bytes_BC_big = math::Z_bytes_BC<endian::big, byte>;

    template <endian r, Word word> struct oriented<r, word>;

    template <endian r, Word word, size_type size> struct oriented<r, word, size>;
}

namespace data::encoding {
    using math::number::Z_bytes;
    using math::N_bytes;
    using math::ubound;
    using math::bound;
}

// functions for reading and wriing these numbers in various formats.
// we also have base58 but that works a priori for any number.

// string encodings.
namespace data::encoding::decimal {

    constexpr bool valid (string_view s);

    template <endian::order r, Word word> maybe<N_bytes<r, word>> read (string_view s);

    struct string;

    string write (const N &);

    std::ostream &write (std::ostream &, const N &);

    template <endian::order r, size_type x, Word word>
    std::ostream &write (std::ostream &o, const ubound<r, x, word> &);

    template <endian::order r, size_type x, Word word>
    string write (const ubound<r, x, word> &);

    template <endian::order r, Word word> string write (const N_bytes<r, word> &z);

    template <endian::order r, Word word>
    std::ostream inline &write (std::ostream &o, const N_bytes<r, word> &n) {
        return o << static_cast<std::string> (write (n));
    }

    constexpr bool valid (string_view s);

}

namespace data::encoding::signed_decimal {
    constexpr bool valid (string_view s);

    template <endian::order r, negativity neg, Word word = byte>
    maybe<Z_bytes<r, neg, word>> read (string_view);

    struct string;

    string write (const Z &);

    std::ostream &write (std::ostream &, const Z &);

    template <endian::order r, size_type x, Word word>
    std::ostream &write (std::ostream &o, const bound<r, x, word> &);

    template <endian::order r, size_type x, Word word>
    string write (const bound<r, x, word> &);

    template <endian::order r, negativity neg, Word word>
    string write (const Z_bytes<r, neg, word> &);

    template <endian::order r, negativity neg, Word word>
    std::ostream &write (std::ostream &o, const Z_bytes<r, neg, word> &);

}

namespace data::encoding::hexidecimal {
    constexpr bool valid (string_view s);

    std::ostream &write (std::ostream &, const N &, hex_case = hex_case::lower);

    std::ostream &write (std::ostream &, const Z &, hex_case = hex_case::lower, negativity = negativity::twos);

    template <endian::order r, Word word>
    maybe<oriented<r, word>> read (string_view);

    template <endian::order r, Word word>
    std::ostream &write (std::ostream &, const oriented<r, word> &, hex_case q = hex_case::lower);

    template <endian::order r, Word word, size_type size>
    std::ostream &write (std::ostream &, const oriented<r, word, size> &, hex_case q = hex_case::lower);

    template <hex_case zz> struct string;

    template <hex_case zz, endian::order r, Word word>
    string<zz> write (const oriented<r, word> &);

    template <hex_case zz, endian::order r, Word word, size_type size>
    string<zz> write (const oriented<r, word, size> &);

    template <negativity, hex_case> struct integer;

    template <hex_case zz, endian::order r, negativity neg, Word word>
    integer<neg, zz> write (const Z_bytes<r, neg, word> &);

    template <hex_case zz> integer<negativity::nones, zz> write (const N &);

    template <hex_case zz, negativity n = negativity::twos> integer<n, zz> write (const Z &);

}

namespace data::encoding::natural {

    template <endian::order r, Word word>
    maybe<N_bytes<r, word>> read (string_view s);

}

namespace data::encoding::integer {

    template <endian::order r, negativity neg, Word word>
    maybe<Z_bytes<r, neg, word>> read (string_view s);

    template <endian::order r, negativity neg, Word word>
    std::ostream &write (std::ostream &, const Z_bytes<r, neg, word> &);

}

namespace data::math::number {

    /*************************************************************/
    /*             read from and write to streams.               */
    /*************************************************************/

    std::ostream &operator << (std::ostream &o, const Z &n);
    std::ostream &operator << (std::ostream &o, const N &n);

    std::istream &operator >> (std::istream &i, Z &z);
    std::istream &operator >> (std::istream &i, N &n);

    template <endian r, negativity neg, Word word>
    std::ostream &operator << (std::ostream &o, const Z_bytes<r, neg, word> &n);

    template <endian r, negativity neg, Word word>
    std::istream &operator >> (std::istream &o, Z_bytes<r, neg, word> &n);

    template <endian r, negativity neg, Word word>
    writer<word> &operator << (writer<word> &o, const Z_bytes<r, neg, word> &n);

    template <endian r, negativity neg, Word word>
    reader<word> &operator >> (reader<word> &o, Z_bytes<r, neg, word> &n);

    template <endian r, Word word>
    std::ostream &operator << (std::ostream &o, const N_bytes<r, word> &n);

    template <endian r, Word word>
    std::istream &operator >> (std::istream &o, N_bytes<r, word> &n);

    template <bool u, data::endian r, size_type x, Word word>
    std::ostream &operator << (std::ostream &s, const bounded<u, r, x, word> &n);

    template <bool u, data::endian r, size_type x, Word word>
    std::istream &operator >> (std::istream &i, const bounded<u, r, x, word> &n);

    template <bool u, data::endian r, size_type x, Word word>
    writer<word> &operator << (writer<word> &o, const bounded<u, r, x, word> &n);

    template <bool u, data::endian r, size_type x, Word word>
    reader<word> &operator >> (reader<word> &o, bounded<u, r, x, word> &n);

    // increment and decrement.
    Z &operator ++ (Z &);
    Z &operator -- (Z &);

    Z operator ++ (Z &, int);
    Z operator -- (Z &, int);

    N &operator ++ (N &);
    N &operator -- (N &);

    N operator ++ (N &, int);
    N operator -- (N &, int);

    template <> struct increment<N> {
        nonzero<N> operator () (const N &);
    };

    template <> struct increment<Z> {
        Z operator () (const Z &);
    };

    template <> struct decrement<Z> {
        Z operator () (const Z &);
    };

    template <> struct decrement<N> {
        N operator () (const nonzero<N> &);
        N operator () (const N &);
    };

    //pre increment and decrement
    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator ++ (Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator -- (Z_bytes<r, neg, word> &);

    // post-increment and decrement
    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator ++ (Z_bytes<r, neg, word> &, int);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator -- (Z_bytes<r, neg, word> &, int);

    template <endian r, negativity neg, Word word>
    struct increment<Z_bytes<r, neg, word>> {
        Z_bytes<r, neg, word> operator () (const Z_bytes<r, neg, word> &);
    };

    template <endian r, negativity neg, Word word>
    struct decrement<Z_bytes<r, neg, word>> {
        Z_bytes<r, neg, word> operator () (const Z_bytes<r, neg, word> &);
    };

    template <endian r, Word word> struct increment<N_bytes<r, word>> {
        nonzero<N_bytes<r, word>> operator () (const N_bytes<r, word> &);
    };

    template <endian r, Word word> struct decrement<N_bytes<r, word>> {
        N_bytes<r, word> operator () (const nonzero<N_bytes<r, word>> &);
        N_bytes<r, word> operator () (const N_bytes<r, word> &);
    };

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> operator ++ (bounded<u, r, size, word> &, int);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> &operator ++ (bounded<u, r, size, word> &);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> operator -- (bounded<u, r, size, word> &, int);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> &operator -- (bounded<u, r, size, word> &);

    template <endian r, size_type x, Word word>
    struct increment<ubound<r, x, word>> {
        constexpr nonzero<ubound<r, x, word>> operator () (const ubound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct decrement<ubound<r, x, word>> {
        constexpr ubound<r, x, word> operator () (const nonzero<ubound<r, x, word>> &);
        constexpr ubound<r, x, word> operator () (const ubound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct increment<bound<r, x, word>> {
        constexpr bound<r, x, word> operator () (const bound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct decrement<bound<r, x, word>> {
        constexpr bound<r, x, word> operator () (const bound<r, x, word> &);
    };

    /*************************************************************/
    /*                           Size                            */
    /*************************************************************/

    template <endian r, negativity neg, Word word>
    bool is_minimal (const Z_bytes<r, neg, word> &x);

    template <endian r, Word word>
    size_type minimal_size (const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    size_type minimal_size (const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    N_bytes<r, word> extend (const N_bytes<r, word> &, size_type);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> extend (const Z_bytes<r, neg, word> &, size_type);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> trim (const Z_bytes<r, neg, word> &);
}

namespace data::hex {
    template <hex_case zz> using uint = encoding::hexidecimal::integer<negativity::nones, zz>;
    template <hex_case zz> using int2 = encoding::hexidecimal::integer<negativity::twos, zz>;
    template <hex_case zz> using intBC = encoding::hexidecimal::integer<negativity::BC, zz>;
    template <negativity neg, hex_case zz> using integer = encoding::hexidecimal::integer<neg, zz>;
}

namespace data {
    using dec_uint = encoding::decimal::string;
    using dec_int = encoding::signed_decimal::string;

    template <hex_case zz>
    struct make_signed<hex::intBC<zz>> {
        using type = hex::intBC<zz>;
    };

    // signed versus unsigned.
    template <endian r, size_type x, Word word>
    struct make_unsigned<math::ubound<r, x, word>> {
        using type = math::ubound<r, x, word>;
    };

    template <endian r, size_type x, Word word>
    struct make_signed<math::ubound<r, x, word>> {
        using type = math::bound<r, x, word>;
    };

    template <endian r, size_type x, Word word>
    struct make_unsigned<math::bound<r, x, word>> {
        using type = math::ubound<r, x, word>;
    };

    template <endian r, size_type x, Word word>
    struct make_signed<math::bound<r, x, word>> {
        using type = math::bound<r, x, word>;
    };

    template <endian a, Word word>
    struct make_signed<math::Z_bytes_BC<a, word>> {
        using type = math::Z_bytes_BC<a, word>;
    };

    template <endian a, negativity nb, endian c, negativity nd, Word word>
    bool identical (const math::number::Z_bytes<a, nb, word> &, const math::number::Z_bytes<c, nd, word> &);

    template<negativity negl, hex_case b, negativity negr, hex_case d>
    bool identical (const hex::integer<negl, b> &, const hex::integer<negr, d> &);

    template <bool u, endian e, size_type size, Word word>
    struct twice<math::number::bounded<u, e, size, word>> {
        using type = math::number::bounded<u, e, size * 2, word>;
    };

}

namespace data::math::number {

    /*************************************************************/
    /*                 equality and comparison.                  */
    /*************************************************************/

    // For N, Z
    bool operator == (const Z &, const Z &);
    std::strong_ordering operator <=> (const Z &, const Z &);

    bool operator == (const N &, const N &);
    std::strong_ordering operator <=> (const N &, const N &);

    // N_bytes, Z_bytes
    template <endian r, negativity neg, Word word>
    bool operator == (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity negl, negativity negr, Word word> requires (negl != negr)
    bool operator == (const Z_bytes<r, negl, word> &, const Z_bytes<r, negr, word> &);

    template <endian rl, endian rr, negativity cl, negativity cr, Word wl, Word wr>
    std::weak_ordering operator <=> (const Z_bytes<rl, cl, wl> &a, const Z_bytes<rr, cr, wr> &b);

    // bounded
    template <bool x, endian r, size_type n, bool y, endian o, size_type z, Word word>
    constexpr bool operator == (const bounded<x, r, n, word> &, const bounded<y, o, z, word> &);

    template <endian r, size_type size, Word word>
    constexpr std::strong_ordering operator <=> (const bound<r, size, word> &, const bound<r, size, word> &);

    template <endian r, size_type size, Word word>
    constexpr std::strong_ordering operator <=> (const ubound<r, size, word> &, const ubound<r, size, word> &);

    template <bool x, endian r, size_type n, bool y, endian o, size_type z, Word word>
    constexpr std::strong_ordering operator <=> (const bounded<x, r, n, word> &, const bounded<y, o, z, word> &);

    // comparisons of N/Z with N_bytes/Z_bytes and bounded types.
    template <bool is_signed, endian r, size_type size, Word word>
    bool operator == (const Z &, const bounded<is_signed, r, size, word> &);

    template <bool is_signed, endian r, size_type size, Word word>
    std::strong_ordering operator <=> (const Z &, const bounded<is_signed, r, size, word> &);

    template <bool is_signed, endian r, size_type size, Word word>
    bool operator == (const N &, const bounded<is_signed, r, size, word> &);

    template <bool is_signed, endian r, size_type size, Word word>
    std::strong_ordering operator <=> (const N &, const bounded<is_signed, r, size, word> &);

    template <endian r, negativity neg, Word word>
    bool operator == (const Z &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    std::strong_ordering operator <=> (const Z &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    bool operator == (const N &, const N_bytes<r, word> &);

    template <endian r, Word word>
    std::strong_ordering operator <=> (const N &, const N_bytes<r, word> &);

    // Equality of _bytes types with bounded
    template <endian r, size_type size, endian o, Word word>
    bool operator == (const bound<r, size, word> &, const Z_bytes<o, negativity::twos, word> &);

    template <endian r, size_type size, endian o, Word word>
    std::weak_ordering operator <=> (const bound<r, size, word> &, const Z_bytes<o, negativity::twos, word> &);

    template <endian r, size_type size, endian o, Word word>
    bool operator == (const ubound<r, size, word> &, const N_bytes<o, word> &);

    template <endian r, size_type size, endian o, Word word>
    std::weak_ordering operator <=> (const ubound<r, size, word> &, const N_bytes<o, word> &);

    template <endian r, size_type size, Word word,
    endian o, negativity neg, Word w>
    std::weak_ordering operator <=> (const ubound<r, size, word> &, const Z_bytes<o, neg, w> &);

    // comparisons with endian integral types.
    template <bool x, endian r, size_type n, bool y, endian o, size_type z, Word word>
    constexpr bool operator == (const bounded<x, r, n, word> &, const endian_integral<y, o, z> &);

    template <bool x, endian r, size_type n, bool y, endian o, size_type z, Word word>
    constexpr std::strong_ordering operator <=> (const bounded<x, r, n, word> &, const endian_integral<y, o, z> &);

    // comparisons with built-in types.
    template <std::integral I> bool operator == (const N &, I);

    template <std::integral I> bool operator == (const Z &, I);

    template <std::integral I> std::strong_ordering operator <=> (const N &, I);

    template <std::integral I> std::strong_ordering operator <=> (const Z &, I);

    template <endian r, negativity neg, Word word, std::integral I>
    bool operator == (const Z_bytes<r, neg, word> &, I);

    template <endian r, negativity neg, Word word, std::integral I>
    std::weak_ordering operator <=> (const Z_bytes<r, neg, word> &, I);

    template <bool u, endian r, size_type size, Word word, std::integral I>
    constexpr bool operator == (const bounded<u, r, size, word> &, I);

    template <bool u, endian r, size_type size, Word word, std::integral I>
    constexpr std::strong_ordering operator <=> (const bounded<u, r, size, word> &, I x);

    /*************************************************************/
    /*                      bit operations                       */
    /*************************************************************/

    // bit negate
    Z operator ~ (const N &);
    Z operator ~ (const Z &);

    Z operator | (const Z &, const Z &);
    Z operator & (const Z &, const Z &);
    Z operator ^ (const Z &, const Z &);

    N operator | (const N &, const N &);
    N operator & (const N &, const N &);
    N operator ^ (const N &, const N &);

    Z operator << (const Z &, int);
    Z operator >> (const Z &, int);

    N operator << (const N &, int);
    N operator >> (const N &, int);

    template <std::unsigned_integral I> N operator ^ (const N &, I);

    template <std::unsigned_integral I> N operator & (const N &, I);

    template <std::unsigned_integral I> N operator | (const N &, I);

    Z &operator &= (Z &, const Z &);
    Z &operator |= (Z &, const Z &);
    Z &operator ^= (Z &, const Z &);

    N &operator &= (N &, const N &);
    N &operator |= (N &, const N &);
    N &operator ^= (N &, const N &);

    template <std::unsigned_integral I> N &operator &= (N &, I);
    template <std::unsigned_integral I> N &operator |= (N &, I);
    template <std::unsigned_integral I> N &operator ^= (N &, I);

    template <std::integral I> Z &operator &= (Z &, I);
    template <std::integral I> Z &operator |= (Z &, I);
    template <std::integral I> Z &operator ^= (Z &, I);

    Z &operator <<= (Z &, int);
    Z &operator >>= (Z &, int);

    N &operator <<= (N &, int);
    N &operator >>= (N &, int);

    // bit operations for bounded types.
    template <bool u, endian r, size_type x, Word word>
    constexpr bounded<u, r, x, word> operator ~ (const bounded<u, r, x, word> &);

    template <bool u, endian r, size_type x, Word word>
    constexpr bounded<u, r, x, word> operator ^ (const bounded<u, r, x, word> &, const bounded<u, r, x, word> &);

    template <bool u, endian r, size_type x, Word word>
    constexpr bounded<u, r, x, word> operator & (const bounded<u, r, x, word> &, const bounded<u, r, x, word> &);

    template <bool u, endian r, size_type x, Word word>
    constexpr bounded<u, r, x, word> operator | (const bounded<u, r, x, word> &, const bounded<u, r, x, word> &);

    template <bool u, endian r, size_type size, Word word, std::integral I>
    constexpr bounded<u, r, size, word> operator << (const bounded<u, r, size, word> &, I);

    template <bool u, endian r, size_type size, Word word, std::integral I>
    constexpr bounded<u, r, size, word> operator >> (const bounded<u, r, size, word> &, I);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> &operator &= (bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> &operator |= (bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> &operator ^= (bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> &operator &= (ubound<r, size, word> &, const bound<r, size, word> &);

    template <bool u, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> &operator |= (ubound<r, size, word> &, const bound<r, size, word> &);

    template <bool u, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> &operator ^= (ubound<r, size, word> &, const bound<r, size, word> &);

    template <bool u, endian r, size_type size, Word word, std::integral I>
    constexpr bounded<u, r, size, word> &operator <<= (bounded<u, r, size, word> &, I);

    template <bool u, endian r, size_type size, Word word, std::integral I>
    constexpr bounded<u, r, size, word> &operator >>= (bounded<u, r, size, word> &, I);

    // bit negate
    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator ~ (const N_bytes<r, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator ~ (const Z_bytes<r, negativity::twos, word> &);

    // basic bit operations.
    template <endian r, Word word>
    N_bytes<r, word> operator & (const N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator & (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    N_bytes<r, word> &operator &= (N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator &= (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    N_bytes<r, word> operator | (const N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator | (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    N_bytes<r, word> &operator |= (N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator |= (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    N_bytes<r, word> operator ^ (const N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator ^ (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    N_bytes<r, word> &operator ^= (N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator ^= (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    // bit xor
    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> operator ^ (const N_bytes<r, word> &, I x);

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> operator ^ (I x, const N_bytes<r, word> &);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> &operator ^= (N_bytes<r, word> &, I x);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator ^= (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator ^ (const Z_bytes<r, negativity::twos, word> &, const N_bytes<r, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator ^ (const N_bytes<r, word> &, const Z_bytes<r, negativity::twos, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> &operator ^=
    (Z_bytes<r, negativity::twos, word> &, const N_bytes<r, word> &);

    template <endian r, Word word, std::integral I>
    Z_bytes<r, negativity::twos, word> operator ^ (const Z_bytes<r, negativity::twos, word> &, I x);

    template <std::integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator ^ (I x, const Z_bytes<r, negativity::twos, word> &);

    template <endian r, Word word, std::integral I>
    Z_bytes<r, negativity::twos, word> &operator ^= (Z_bytes<r, negativity::twos, word> &, I x);

    // bit and
    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> operator & (const N_bytes<r, word> &, I x);

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> operator & (I x, const N_bytes<r, word> &);

    template <endian r, Word word, std::signed_integral I>
    Z_bytes<r, negativity::twos, word> operator & (const N_bytes<r, word> &, I x);

    template <std::signed_integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator & (I x, const N_bytes<r, word> &);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> &operator &= (N_bytes<r, word> &, I x);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator & (const Z_bytes<r, negativity::twos, word> &, const N_bytes<r, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator & (const N_bytes<r, word> &, const Z_bytes<r, negativity::twos, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> &operator &=
    (Z_bytes<r, negativity::twos, word> &, const N_bytes<r, word> &);

    template <endian r, Word word, std::integral I>
    Z_bytes<r, negativity::twos, word> operator & (const Z_bytes<r, negativity::twos, word> &, I x);

    template <std::integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator & (I x, const Z_bytes<r, negativity::twos, word> &);

    template <endian r, Word word, std::integral I>
    Z_bytes<r, negativity::twos, word> &operator &= (Z_bytes<r, negativity::twos, word> &, I x);

    // bit or
    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> operator | (const N_bytes<r, word> &, I x);

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> operator | (I x, const N_bytes<r, word> &);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> &operator |= (N_bytes<r, word> &, I x);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator | (const Z_bytes<r, negativity::twos, word> &, const N_bytes<r, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator | (const N_bytes<r, word> &, const Z_bytes<r, negativity::twos, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> &operator |=
    (Z_bytes<r, negativity::twos, word> &, const N_bytes<r, word> &);

    template <endian r, Word word, std::integral I>
    Z_bytes<r, negativity::twos, word> operator | (const Z_bytes<r, negativity::twos, word> &, I x);

    template <std::integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator | (I x, const Z_bytes<r, negativity::twos, word> &);

    template <endian r, Word word, std::integral I>
    Z_bytes<r, negativity::twos, word> &operator |= (Z_bytes<r, negativity::twos, word> &, I x);

    // bit shift
    template <endian r, Word word>
    N_bytes<r, word> operator << (const N_bytes<r, word> &, int);

    template <endian r, Word word>
    N_bytes<r, word> operator >> (const N_bytes<r, word> &, int);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator << (const Z_bytes<r, neg, word> &, int);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator >> (const Z_bytes<r, neg, word> &, int);

    template <endian r, Word word>
    N_bytes<r, word> &operator <<= (N_bytes<r, word> &, int64);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator <<= (Z_bytes<r, neg, word> &, int64);

    template <endian r, Word word>
    N_bytes<r, word> &operator >>= (N_bytes<r, word> &, int64);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator >>= (Z_bytes<r, neg, word> &, int64);

    // logical (only for Bitcoin style numbers)
    template <endian r, Word word>
    Z_bytes<r, negativity::BC, word> operator ! (const Z_bytes<r, negativity::BC, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::BC, word> operator && (const Z_bytes<r, negativity::BC, word> &, const Z_bytes<r, negativity::BC, word> &);

    template <endian r, Word word>
    Z_bytes<r, negativity::BC, word> operator || (const Z_bytes<r, negativity::BC, word> &, const Z_bytes<r, negativity::BC, word> &);

    // bit arithmetic with built-in types.
    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> operator & (const ubound<r, size, word> &, I);

    template <std::integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator & (I, const ubound<r, size, word> &);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> operator & (const bound<r, size, word> &, I);

    template <std::signed_integral I, endian r, size_type size, Word word>
    constexpr bound<r, size, word> operator & (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::unsigned_integral I>
    constexpr ubound<r, size, word> operator & (const bound<r, size, word> &, I);

    template <std::unsigned_integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator & (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> &operator &= (ubound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> &operator &= (bound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> operator ^ (const ubound<r, size, word> &, I);

    template <std::integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator ^ (I, const ubound<r, size, word> &);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> operator ^ (const bound<r, size, word> &, I);

    template <std::signed_integral I, endian r, size_type size, Word word>
    constexpr bound<r, size, word> operator ^ (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::unsigned_integral I>
    constexpr ubound<r, size, word> operator ^ (const bound<r, size, word> &, I);

    template <std::unsigned_integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator ^ (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> &operator ^= (ubound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> &operator ^= (bound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> operator | (const ubound<r, size, word> &, I);

    template <std::integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator | (I, const ubound<r, size, word> &);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> operator | (const bound<r, size, word> &, I);

    template <std::signed_integral I, endian r, size_type size, Word word>
    constexpr bound<r, size, word> operator | (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::unsigned_integral I>
    constexpr ubound<r, size, word> operator | (const bound<r, size, word> &, I);

    template <std::unsigned_integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator | (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> &operator |= (ubound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> &operator |= (bound<r, size, word> &, I);

    /*************************************************************/
    /*                        Arithmetic                         */
    /*************************************************************/

    // negation
    Z operator - (const N &);
    Z operator - (const Z &);

    // negation
    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator - (const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator - (const Z_bytes<r, neg, word> &);

    // negate
    template <bool u, endian r, size_type x, Word word>
    constexpr bounded<u, r, x, word> operator - (const bounded<u, r, x, word> &);

    Z operator + (const Z &, const Z &);
    Z operator - (const Z &, const Z &);
    Z operator * (const Z &, const Z &);

    N operator + (const N &, const N &);
    N operator - (const N &, const N &);
    N operator * (const N &, const N &);

    template <std::integral I> Z operator + (const Z &, I);

    template <std::integral I> Z operator - (const Z &, I);

    template <std::integral I> Z operator * (const Z &, I);

    template <std::signed_integral I> Z operator + (const N &, I);

    template <std::signed_integral I> Z operator - (const N &, I);

    template <std::signed_integral I> Z operator * (const N &, I);

    template <std::unsigned_integral I> N operator + (const N &, I);

    template <std::unsigned_integral I> N operator - (const N &, I);

    template <std::unsigned_integral I> N operator * (const N &, I);

    Z operator / (const Z &, const Z &);
    N operator / (const N &, const N &);

    template <std::integral I> Z operator / (const Z &, I);
    template <std::unsigned_integral I> N operator / (const N &, I);
    template <std::signed_integral I> Z operator / (const N &, I);

    Z operator % (const Z &, const Z &);
    N operator % (const Z &, const N &);
    N operator % (const N &, const N &);

    template <std::integral I> I operator % (const Z &, I);
    template <std::integral I> I operator % (const N &, I);

    Z &operator += (Z &, const Z &);
    Z &operator -= (Z &, const Z &);
    Z &operator *= (Z &, const Z &);
    Z &operator /= (Z &, const Z &);
    Z &operator %= (Z &, const Z &);

    N &operator += (N &, const N &);
    N &operator -= (N &, const N &);
    N &operator *= (N &, const N &);
    N &operator /= (N &, const N &);
    N &operator %= (N &, const N &);

    template <std::unsigned_integral I> N &operator += (N &, I);
    template <std::unsigned_integral I> N &operator -= (N &, I);
    template <std::unsigned_integral I> N &operator *= (N &, I);
    template <std::unsigned_integral I> N &operator /= (N &, I);
    template <std::unsigned_integral I> N &operator %= (N &, I);

    template <std::integral I> Z &operator += (Z &, I);
    template <std::integral I> Z &operator -= (Z &, I);
    template <std::integral I> Z &operator *= (Z &, I);
    template <std::integral I> Z &operator /= (Z &, I);

    // arithmetic
    template <endian r, Word word>
    N_bytes<r, word> operator + (const N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, Word word>
    N_bytes<r, word> operator - (const N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, Word word>
    N_bytes<r, word> operator * (const N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator + (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator - (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator * (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator + (const Z_bytes<r, neg, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator - (const Z_bytes<r, neg, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator + (const N_bytes<r, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator - (const N_bytes<r, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator * (const Z_bytes<r, neg, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator * (const N_bytes<r, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> operator + (const N_bytes<r, word> &, I);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> operator - (const N_bytes<r, word> &, I);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> operator * (const N_bytes<r, word> &, I);

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> operator + (I, const N_bytes<r, word> &);

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> operator - (I, const N_bytes<r, word> &);

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> operator * (I, const N_bytes<r, word> &);

    template <endian r, Word word, std::signed_integral I>
    Z_bytes<r, negativity::twos, word> operator + (const N_bytes<r, word> &, I);

    template <endian r, Word word, std::signed_integral I>
    Z_bytes<r, negativity::twos, word> operator - (const N_bytes<r, word> &, I);

    template <endian r, Word word, std::signed_integral I>
    Z_bytes<r, negativity::twos, word> operator * (const N_bytes<r, word> &, I);

    template <std::signed_integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator + (I, const N_bytes<r, word> &);

    template <std::signed_integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator - (I, const N_bytes<r, word> &);

    template <std::signed_integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> operator * (I, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word, std::integral I>
    Z_bytes<r, neg, word> operator + (const Z_bytes<r, neg, word> &, I);

    template <endian r, negativity neg, Word word, std::integral I>
    Z_bytes<r, neg, word> operator - (const Z_bytes<r, neg, word> &, I);

    template <endian r, negativity neg, Word word, std::integral I>
    Z_bytes<r, neg, word> operator * (const Z_bytes<r, neg, word> &, I);

    template <std::integral I, endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator + (I, const Z_bytes<r, neg, word> &);

    template <std::integral I, endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator - (I, const Z_bytes<r, neg, word> &);

    template <std::integral I, endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator * (I, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    N_bytes<r, word> &operator += (N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator += (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    math::Z_bytes<r, word> &operator += (math::Z_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, Word word>
    N_bytes<r, word> &operator -= (N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator -= (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    math::Z_bytes<r, word> &operator -= (math::Z_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, Word word>
    N_bytes<r, word> &operator *= (N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator *= (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    math::Z_bytes<r, word> &operator *= (math::Z_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> &operator += (N_bytes<r, word> &, I);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> &operator -= (N_bytes<r, word> &, I);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> &operator *= (N_bytes<r, word> &, I);

    template <endian r, Word word, std::integral I>
    math::Z_bytes<r, word> &operator += (math::Z_bytes<r, word> &, I);

    template <endian r, Word word, std::integral I>
    math::Z_bytes<r, word> &operator -= (math::Z_bytes<r, word> &, I);

    template <endian r, Word word, std::integral I>
    math::Z_bytes<r, word> &operator *= (math::Z_bytes<r, word> &, I);

    template <endian r, Word word, std::integral I>
    Z_bytes_BC<r, word> &operator += (Z_bytes_BC<r, word> &, I);

    template <endian r, Word word, std::integral I>
    Z_bytes_BC<r, word> &operator -= (Z_bytes_BC<r, word> &, I);

    template <endian r, Word word, std::integral I>
    Z_bytes_BC<r, word> &operator *= (Z_bytes_BC<r, word> &, I);

    // plus
    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> operator + (const bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> &operator += (bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    // minus
    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> operator - (const bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> &operator -= (bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    // times
    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> operator * (const bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    template <bool u, endian r, size_type size, Word word>
    constexpr bounded<u, r, size, word> &operator *= (bounded<u, r, size, word> &, const bounded<u, r, size, word> &);

    // basic arithmetic with automatic conversions to unsigned.
    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> &operator += (ubound<r, size, word> &, const bound<r, size, word> &);

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> &operator -= (ubound<r, size, word> &, const bound<r, size, word> &);

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> &operator *= (ubound<r, size, word> &, const bound<r, size, word> &);

    // basic arithmetic with built-in types.
    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> operator + (const ubound<r, size, word> &, I);

    template <std::integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator + (I, const ubound<r, size, word> &);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> operator + (const bound<r, size, word> &, I);

    template <std::signed_integral I, endian r, size_type size, Word word>
    constexpr bound<r, size, word> operator + (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::unsigned_integral I>
    constexpr ubound<r, size, word> operator + (const bound<r, size, word> &, I);

    template <std::unsigned_integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator + (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> &operator += (ubound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> &operator += (bound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> operator - (const ubound<r, size, word> &, I);

    template <std::integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator - (I, const ubound<r, size, word> &);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> operator - (const bound<r, size, word> &, I);

    template <std::signed_integral I, endian r, size_type size, Word word>
    constexpr bound<r, size, word> operator - (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::unsigned_integral I>
    constexpr ubound<r, size, word> operator - (const bound<r, size, word> &, I);

    template <std::unsigned_integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator - (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> &operator -= (ubound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> &operator -= (bound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> operator * (const ubound<r, size, word> &, I);

    template <std::integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator * (I, const ubound<r, size, word> &);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> operator * (const bound<r, size, word> &, I);

    template <std::signed_integral I, endian r, size_type size, Word word>
    constexpr bound<r, size, word> operator * (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::unsigned_integral I>
    constexpr ubound<r, size, word> operator * (const bound<r, size, word> &, I);

    template <std::unsigned_integral I, endian r, size_type size, Word word>
    constexpr ubound<r, size, word> operator * (I, const bound<r, size, word> &);

    template <endian r, size_type size, Word word, std::integral I>
    constexpr ubound<r, size, word> &operator *= (ubound<r, size, word> &, I);

    template <endian r, size_type size, Word word, std::signed_integral I>
    constexpr bound<r, size, word> &operator *= (bound<r, size, word> &, I);

    // mod and divmod
    template <bool u, endian r, size_type x, Word word>
    constexpr bounded<u, r, x, word> operator / (const bounded<u, r, x, word> &, const bounded<u, r, x, word> &);

    template <bool u, endian r, size_type x, Word word>
    constexpr bounded<u, r, x, word> operator % (const bounded<u, r, x, word> &, const bounded<u, r, x, word> &);

    // division
    template <endian r, Word word>
    N_bytes<r, word> operator / (const N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator / (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator / (const N_bytes<r, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator / (const Z_bytes<r, neg, word> &, const N_bytes<r, word> &);

    template <endian r, Word word>
    N_bytes<r, word> operator / (const N_bytes<r, word> &, uint64);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator / (const Z_bytes<r, neg, word> &, int64);

    template <endian r, Word word>
    N_bytes<r, word> operator % (const Z_bytes<r, negativity::twos, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> operator % (const Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    // TODO what's with all these uint64s?
    template <endian r, Word word>
    uint64 operator % (const N_bytes<r, word> &, uint64);

    template <endian r, negativity neg, Word word>
    uint64 operator % (const Z_bytes<r, neg, word> &, uint64);

    template <endian r, Word word>
    N_bytes<r, word> &operator /= (N_bytes<r, word> &, const N_bytes<r, word> &);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator /= (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> &operator /= (N_bytes<r, word> &, I);

    template <endian r, negativity neg, Word word, std::integral I>
    Z_bytes<r, neg, word> &operator /= (Z_bytes<r, neg, word> &, I);

    template <endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> &operator %= (Z_bytes<r, neg, word> &, const Z_bytes<r, neg, word> &);

    template <endian r, Word word>
    N_bytes<r, word> &operator %= (N_bytes<r, word> &, uint64);

    template <bool a, bool b, endian r, size_type x, Word word>
    constexpr ubound<r, x, word> inline operator ^ (const bounded<a, r, x, word> &n, const bounded<b, r, x, word> &m) {
        return ubound<r, x, word> (n) ^ ubound<r, x, word> (m);
    }

    template <bool a, bool b, endian r, size_type x, Word word>
    constexpr ubound<r, x, word> inline operator & (const bounded<a, r, x, word> &n, const bounded<b, r, x, word> &m) {
        return ubound<r, x, word> (n) & ubound<r, x, word> (m);
    }

    template <bool a, bool b, endian r, size_type x, Word word>
    constexpr ubound<r, x, word> inline operator | (const bounded<a, r, x, word> &n, const bounded<b, r, x, word> &m) {
        return ubound<r, x, word> (n) | ubound<r, x, word> (m);
    }

    template <bool a, bool b, endian r, size_type x, Word word>
    constexpr ubound<r, x, word> inline operator + (const bounded<a, r, x, word> &n, const bounded<b, r, x, word> &m) {
        return ubound<r, x, word> (n) + ubound<r, x, word> (m);
    }

    template <bool a, bool b, endian r, size_type x, Word word>
    constexpr ubound<r, x, word> inline operator - (const bounded<a, r, x, word> &n, const bounded<b, r, x, word> &m) {
        return ubound<r, x, word> (n) - ubound<r, x, word> (m);
    }

    template <bool a, bool b, endian r, size_type x, Word word>
    constexpr ubound<r, x, word> inline operator * (const bounded<a, r, x, word> &n, const bounded<b, r, x, word> &m) {
        return ubound<r, x, word> (n) * ubound<r, x, word> (m);
    }

    template <bool a, bool b, endian r, size_type x, Word word>
    constexpr ubound<r, x, word> inline operator / (const bounded<a, r, x, word> &n, const bounded<b, r, x, word> &m) {
        return ubound<r, x, word> (n) / ubound<r, x, word> (m);
    }

    template <bool a, bool b, endian r, size_type x, Word word>
    constexpr ubound<r, x, word> inline operator % (const bounded<a, r, x, word> &n, const bounded<b, r, x, word> &m) {
        return ubound<r, x, word> (n) % ubound<r, x, word> (m);
    }

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> inline &operator &= (ubound<r, size, word> &a, const bound<r, size, word> &b) {
        return a &= ubound<r, size, word> (b);
    }

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> inline &operator |= (ubound<r, size, word> &a, const bound<r, size, word> &b) {
        return a |= ubound<r, size, word> (b);
    }

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> inline &operator ^= (ubound<r, size, word> &a, const bound<r, size, word> &b) {
        return a ^= ubound<r, size, word> (b);
    }

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> inline &operator += (ubound<r, size, word> &a, const bound<r, size, word> &b) {
        return a += ubound<r, size, word> (b);
    }

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> inline &operator -= (ubound<r, size, word> &a, const bound<r, size, word> &b) {
        return a -= ubound<r, size, word> (b);
    }

    template <endian r, size_type size, Word word>
    constexpr ubound<r, size, word> inline &operator *= (ubound<r, size, word> &a, const bound<r, size, word> &b) {
        return a *= ubound<r, size, word> (b);
    }

    // here we have some arithmetic with other number types.

    template <endian r, size_type x, Word word, std::integral I>
    constexpr ubound<r, x, word> operator / (const ubound<r, x, word> &, I);

    template <endian r, size_type x, Word word, std::signed_integral I>
    constexpr bound<r, x, word> operator / (const bound<r, x, word> &, I);

    template <endian r, size_type x, Word word, std::unsigned_integral I>
    constexpr ubound<r, x, word> operator / (const bound<r, x, word> &, I);

    template <endian r, size_type x, Word word>
    constexpr uint64 operator % (const ubound<r, x, word> &, uint64);

    template <endian r, size_type x, Word word>
    constexpr uint64 operator % (const bound<r, x, word> &, uint64);

    template <endian r, size_type x, Word word, std::unsigned_integral I>
    constexpr ubound<r, x, word> &operator /= (ubound<r, x, word> &, I);

    template <endian r, size_type x, Word word, std::integral I>
    constexpr bound<r, x, word> &operator /= (bound<r, x, word> &, I);

    template <endian r, size_type x, Word word>
    constexpr ubound<r, x, word> &operator %= (ubound<r, x, word> &, uint64);

    template <bool u, endian r, size_type x, Word word>
    constexpr bounded<u, r, x, word> &operator /= (bounded<u, r, x, word> &, const bounded<u, r, x, word> &);

    template <bool u, endian r, size_type z, Word word>
    constexpr bounded<u, r, z, word> &operator %= (bounded<u, r, z, word> &, const bounded<u, r, z, word> &);
}

// number operators for string types.
namespace data::encoding {

    namespace decimal {

        // all valid decimal strings are uniquely associated with
        // a natural number, so we can use a strong ordering.
        std::strong_ordering operator <=> (const string &, const string &);

        string &operator ++ (string &);
        string &operator -- (string &);

        string operator ++ (string &, int);
        string operator -- (string &, int);

        string operator + (const string &, const string &);
        string operator - (const string &, const string &);
        string operator * (const string &, const string &);

        string operator << (const string &, int);
        string operator >> (const string &, int);

        signed_decimal::string operator ~ (const string &);
        string operator | (const string &, const string &);
        string operator & (const string &, const string &);
        string operator ^ (const string &, const string &);

        string operator / (const string &, const string &);
        string operator % (const string &, const string &);

        template <std::unsigned_integral I> string operator | (const string &, I);
        template <std::unsigned_integral I> string operator & (const string &, I);
        template <std::unsigned_integral I> string operator ^ (const string &, I);

        template <std::unsigned_integral I> string operator | (I, const string &);
        template <std::unsigned_integral I> string operator & (I, const string &);
        template <std::unsigned_integral I> string operator ^ (I, const string &);

        template <std::signed_integral I> signed_decimal::string operator | (const string &, I);
        template <std::signed_integral I> signed_decimal::string operator & (const string &, I);
        template <std::signed_integral I> signed_decimal::string operator ^ (const string &, I);

        template <std::signed_integral I> signed_decimal::string operator | (I, const string &);
        template <std::signed_integral I> signed_decimal::string operator & (I, const string &);
        template <std::signed_integral I> signed_decimal::string operator ^ (I, const string &);

        template <std::integral I> std::strong_ordering operator <=> (const string &, I);
        template <std::integral I> bool operator == (const string &, I);

    }

    namespace signed_decimal {

        // all valid decimal strings are uniquely associated with
        // a natural number, so we can use a strong ordering.
        std::strong_ordering operator <=> (const string &, const string &);
        std::strong_ordering operator <=> (const decimal::string &, const string &);
        std::strong_ordering operator <=> (const string &, const decimal::string &);

        string &operator ++ (string &);
        string &operator -- (string &);

        string operator ++ (string &, int);
        string operator -- (string &, int);

        string operator - (const string &);

        string operator + (const string &, const string &);
        string operator - (const string &, const string &);
        string operator * (const string &, const string &);

        string operator << (const string &, int);
        string operator >> (const string &, int);

        string operator ~ (const string &);
        string operator | (const string &, const string &);
        string operator & (const string &, const string &);
        string operator ^ (const string &, const string &);

        template <std::integral I> string operator | (const string &, I);
        template <std::integral I> string operator & (const string &, I);
        template <std::integral I> string operator ^ (const string &, I);

        template <std::integral I> string operator | (I, const string &);
        template <std::integral I> string operator & (I, const string &);
        template <std::integral I> string operator ^ (I, const string &);

        string operator / (const string &, const string &);
        string operator % (const string &, const string &);

        string operator + (const string &n, const decimal::string &x);
        string operator - (const string &n, const decimal::string &x);
        string operator * (const string &n, const decimal::string &x);
        string operator | (const string &n, const decimal::string &x);
        string operator ^ (const string &n, const decimal::string &x);
        string operator & (const string &n, const decimal::string &x);
        string operator / (const string &n, const decimal::string &x);

        string operator + (const decimal::string &n, const string &x);
        string operator - (const decimal::string &n, const string &x);
        string operator * (const decimal::string &n, const string &x);
        string operator | (const decimal::string &n, const string &x);
        string operator ^ (const decimal::string &n, const string &x);
        string operator & (const decimal::string &n, const string &x);
        string operator / (const decimal::string &n, const string &x);

        template <std::integral I> string operator + (const string &, I);
        template <std::integral I> string operator - (const string &, I);
        template <std::integral I> string operator * (const string &, I);

        template <std::integral I> string operator + (I, const string &);
        template <std::integral I> string operator - (I, const string &);
        template <std::integral I> string operator * (I, const string &);

        decimal::string operator % (const string &, const decimal::string &x);

        string &operator |= (string &, const string &);
        string &operator &= (string &, const string &);
        string &operator ^= (string &, const string &);

        string &operator += (string &n, const decimal::string &x);
        string &operator -= (string &n, const decimal::string &x);
        string &operator *= (string &n, const decimal::string &x);
        string &operator |= (string &n, const decimal::string &x);
        string &operator &= (string &n, const decimal::string &x);
        string &operator ^= (string &n, const decimal::string &x);
        string &operator /= (string &n, const decimal::string &x);
        string &operator %= (string &n, const decimal::string &x);

    }

    namespace hexidecimal {

        template <negativity c, hex::letter_case x> integer<c, hex::letter_case::upper> to_upper (const integer<c, x> &);
        template <negativity c, hex::letter_case x> integer<c, hex::letter_case::lower> to_lower (const integer<c, x> &);

        // comparison
        template <negativity cl, negativity cr, hex::letter_case cx>
        bool operator == (const integer<cl, cx> &a, const integer<cr, cx> &b);

        // TODO we can improve a lott of these functions by using negativity as a type parameter
        // instead of creating an overload for each one. Internally, we then say if constexpr (neg == nones) etc
        template <hex::letter_case cx>
        std::weak_ordering operator <=> (const integer<negativity::nones, cx> &, const integer<negativity::nones, cx> &);

        template <hex::letter_case cx>
        std::weak_ordering operator <=> (const integer<negativity::twos, cx> &, const integer<negativity::twos, cx> &);

        template <hex::letter_case cx>
        std::weak_ordering operator <=> (const integer<negativity::BC, cx> &, const integer<negativity::BC, cx> &);

        template <negativity c, hex::letter_case cx>
        std::weak_ordering operator <=> (const integer<negativity::nones, cx> &, const integer<c, cx> &);

        template <negativity c, hex::letter_case cx>
        std::weak_ordering operator <=> (const integer<c, cx> &, const integer<negativity::nones, cx> &);

        template <negativity cl, negativity cr, hex::letter_case cx>
        std::weak_ordering operator <=> (const integer<cl, cx> &, const integer<cr, cx> &);

        template <negativity n, hex::letter_case cx, std::integral I>
        bool operator == (const integer<n, cx> &, I);

        template <negativity n, hex::letter_case cx, std::integral I>
        std::weak_ordering operator <=> (const integer<n, cx> &, I);

        // increment and decrement
        template <hex::letter_case cx>
        integer<negativity::nones, cx> &operator ++ (integer<negativity::nones, cx> &);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> &operator ++ (integer<negativity::twos, cx> &);

        template <hex::letter_case cx>
        integer<negativity::BC, cx> &operator ++ (integer<negativity::BC, cx> &);

        template <hex::letter_case cx>
        integer<negativity::nones, cx> &operator -- (integer<negativity::nones, cx> &);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> &operator -- (integer<negativity::twos, cx> &);

        template <hex::letter_case cx>
        integer<negativity::BC, cx> &operator -- (integer<negativity::BC, cx> &);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator ++ (integer<c, cx> &, int);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator -- (integer<c, cx> &, int);

        // basic arithmetic
        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator + (const integer<c, cx> &, const integer<c, cx> &);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator - (const integer<c, cx> &, const integer<c, cx> &);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator * (const integer<c, cx> &, const integer<c, cx> &);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> operator + (const integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> operator - (const integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> operator * (const integer<negativity::nones, cx> &, I);

        template <std::unsigned_integral I, hex::letter_case cx>
        integer<negativity::nones, cx> operator + (I, const integer<negativity::nones, cx> &);

        template <std::unsigned_integral I, hex::letter_case cx>
        integer<negativity::nones, cx> operator - (I, const integer<negativity::nones, cx> &);

        template <std::unsigned_integral I, hex::letter_case cx>
        integer<negativity::nones, cx> operator * (I, const integer<negativity::nones, cx> &);

        template <hex::letter_case cx, std::signed_integral I>
        integer<negativity::twos, cx> operator + (const integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::signed_integral I>
        integer<negativity::twos, cx> operator - (const integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::signed_integral I>
        integer<negativity::twos, cx> operator * (const integer<negativity::nones, cx> &, I);

        template <std::signed_integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator + (I, const integer<negativity::nones, cx> &);

        template <std::signed_integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator - (I, const integer<negativity::nones, cx> &);

        template <std::signed_integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator * (I, const integer<negativity::nones, cx> &);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> operator + (const integer<negativity::twos, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> operator - (const integer<negativity::twos, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> operator * (const integer<negativity::twos, cx> &, I);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator + (I, const integer<negativity::twos, cx> &);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator - (I, const integer<negativity::twos, cx> &);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator * (I, const integer<negativity::twos, cx> &);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::BC, cx> operator + (const integer<negativity::BC, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::BC, cx> operator - (const integer<negativity::BC, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::BC, cx> operator * (const integer<negativity::BC, cx> &, I);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::BC, cx> operator + (I, const integer<negativity::BC, cx> &);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::BC, cx> operator - (I, const integer<negativity::BC, cx> &);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::BC, cx> operator * (I, const integer<negativity::BC, cx> &);

        // division
        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator / (const integer<c, cx> &, const integer<c, cx> &);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator / (const integer<negativity::twos, cx> &, const integer<negativity::nones, cx> &);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator / (const integer<negativity::nones, cx> &, const integer<negativity::twos, cx> &);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> &operator /= (const integer<c, cx> &, const integer<c, cx> &);

        // mod
        template <negativity n, hex::letter_case cx>
        integer<n, cx> operator % (const integer<n, cx> &, const integer<n, cx> &);

        template <negativity n, hex::letter_case cx>
        integer<n, cx> &operator %= (integer<n, cx> &, const integer<n, cx> &);

        template <hex::letter_case cx>
        integer<negativity::nones, cx> operator % (const integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        // bit operations
        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator ~ (const integer<negativity::twos, cx> &);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator ~ (const integer<negativity::nones, cx> &);

        template <negativity neg, hex::letter_case cx>
        integer<neg, cx> operator ^ (const integer<neg, cx> &, const integer<neg, cx> &);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator | (const integer<c, cx> &, const integer<c, cx> &);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator & (const integer<c, cx> &, const integer<c, cx> &);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> &operator |= (const integer<c, cx> &, const integer<c, cx> &);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> &operator &= (const integer<c, cx> &, const integer<c, cx> &);

        template <negativity neg, hex::letter_case cx>
        integer<neg, cx> &operator ^= (integer<neg, cx> &, const integer<neg, cx> &);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> operator | (const integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> operator & (const integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> operator ^ (const integer<negativity::nones, cx> &, I);

        template <std::unsigned_integral I, hex::letter_case cx>
        integer<negativity::nones, cx> operator | (I, const integer<negativity::nones, cx> &);

        template <std::unsigned_integral I, hex::letter_case cx>
        integer<negativity::nones, cx> operator & (I, const integer<negativity::nones, cx> &);

        template <std::unsigned_integral I, hex::letter_case cx>
        integer<negativity::nones, cx> operator ^ (I, const integer<negativity::nones, cx> &);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> operator | (const integer<negativity::twos, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> operator & (const integer<negativity::twos, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> operator ^ (const integer<negativity::twos, cx> &, I);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator | (I, const integer<negativity::twos, cx> &);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator & (I, const integer<negativity::twos, cx> &);

        template <std::integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator ^ (I, const integer<negativity::twos, cx> &);

        template <hex::letter_case cx, std::signed_integral I>
        integer<negativity::twos, cx> operator | (const integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::signed_integral I>
        integer<negativity::twos, cx> operator & (const integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::signed_integral I>
        integer<negativity::twos, cx> operator ^ (const integer<negativity::nones, cx> &, I);

        template <std::signed_integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator | (I, const integer<negativity::nones, cx> &);

        template <std::signed_integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator & (I, const integer<negativity::nones, cx> &);

        template <std::signed_integral I, hex::letter_case cx>
        integer<negativity::twos, cx> operator ^ (I, const integer<negativity::nones, cx> &);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> &operator |= (integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> &operator &= (integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::unsigned_integral I>
        integer<negativity::nones, cx> &operator ^= (integer<negativity::nones, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> &operator |= (integer<negativity::twos, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> &operator &= (integer<negativity::twos, cx> &, I);

        template <hex::letter_case cx, std::integral I>
        integer<negativity::twos, cx> &operator ^= (integer<negativity::twos, cx> &, I);

        // bit shift
        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator << (const integer<c, cx> &, int);

        template <negativity c, hex::letter_case cx>
        integer<c, cx> operator >> (const integer<c, cx> &, int);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator - (const integer<negativity::nones, cx> &);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator - (const integer<negativity::twos, cx> &);

        template <hex::letter_case cx>
        integer<negativity::BC, cx> operator - (const integer<negativity::BC, cx> &);

        // bool operations
        template <hex::letter_case cx>
        integer<negativity::BC, cx> operator ! (const integer<negativity::BC, cx> &);

        template <hex::letter_case cx> integer<negativity::BC, cx> operator &&
        (const integer<negativity::BC, cx> &, const integer<negativity::BC, cx> &);

        template <hex::letter_case cx> integer<negativity::BC, cx> operator ||
        (const integer<negativity::BC, cx> &, const integer<negativity::BC, cx> &);

        // special cases
        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator + (const integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator - (const integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator * (const integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator + (const integer<negativity::nones, cx> &n, const integer<negativity::twos, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator - (const integer<negativity::nones, cx> &n, const integer<negativity::twos, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator * (const integer<negativity::nones, cx> &n, const integer<negativity::twos, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator | (const integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator & (const integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> operator / (const integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> &operator += (integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> &operator -= (integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> &operator *= (integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> &operator |= (integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

        template <hex::letter_case cx>
        integer<negativity::twos, cx> &operator &= (integer<negativity::twos, cx> &n, const integer<negativity::nones, cx> &x);

    }
}

namespace data::math::def {

    template <endian r, negativity neg, Word word = byte>
    using Zb = number::Z_bytes<r, neg, word>;

    template <> struct abs<Z> {
        N operator () (const Z &);
    };

    template <> struct abs<N> {
        N operator () (const N &n);
    };

    template <endian r, Word word>
    struct min<N_bytes<r, word>> {
        const N_bytes<r, word> &operator () (const N_bytes<r, word> &, const N_bytes<r, word> &) const;
    };

    template <endian r, Word word>
    struct max<N_bytes<r, word>> {
        const N_bytes<r, word> &operator () (const N_bytes<r, word> &, const N_bytes<r, word> &) const;
    };

    template <endian r, negativity neg, Word word>
    struct min<number::Z_bytes<r, neg, word>> {
        const number::Z_bytes<r, neg, word> &operator () (const number::Z_bytes<r, neg, word> &, const number::Z_bytes<r, neg, word> &) const;
    };

    template <endian r, negativity neg, Word word>
    struct max<number::Z_bytes<r, neg, word>> {
        const number::Z_bytes<r, neg, word> &operator () (const number::Z_bytes<r, neg, word> &, const number::Z_bytes<r, neg, word> &) const;
    };

    template <negativity neg, hex_case zz>
    struct min<hex::integer<neg, zz>> {
        const hex::integer<neg, zz> &operator () (const hex::integer<neg, zz> &, const hex::integer<neg, zz> &) const;
    };

    template <negativity neg, hex_case zz>
    struct max<hex::integer<neg, zz>> {
        const hex::integer<neg, zz> &operator () (const hex::integer<neg, zz> &, const hex::integer<neg, zz> &) const;
    };

    template <> struct times<Z> {
        Z operator () (const Z &a, const Z &b);
        nonzero<Z> operator () (const nonzero<Z> &a, const nonzero<Z> &b);
    };

    template <> struct divmod<N, N> {
        division<N, N> operator () (const N &a, const nonzero<N> &b);
    };

    template <> struct divmod<Z, N> {
        division<Z, N> operator () (const Z &a, const nonzero<N> &b);
    };

    template <> struct divmod<Z, Z> {
        division<Z, N> operator () (const Z &a, const nonzero<Z> &b);
    };

    template <> struct identity<plus<Z>, Z> {
        Z operator () ();
    };

    template <> struct inverse<plus<Z>, Z> {
        Z operator () (const Z &a, const Z &b);
    };

    template <> struct identity<times<Z>, Z> {
        Z operator () ();
    };

    template <> struct bit_xor<N> {
        N operator () (const N &a, const N &b);
    };

    template <> struct bit_xor<Z> {
        Z operator () (const Z &, const Z &);
    };

    template <> struct div_2_pow<N> {
        N operator () (const N &a, uint32);
    };

    template <> struct div_2_pow<Z> {
        Z operator () (const Z &a, uint32);
    };

    template <endian r, Word word>
    struct div_2_pow<math::N_bytes<r, word>> {
        N_bytes<r, word> operator () (const N_bytes<r, word> &x, uint32 exp);
    };

    template <endian r, negativity neg, Word word>
    struct div_2_pow<number::Z_bytes<r, neg, word>> {
        number::Z_bytes<r, neg, word> operator () (const number::Z_bytes<r, neg, word> &x, uint32 exp);
    };

    template <> struct mod_2<N> {
        N operator () (const N &a);
    };

    template <> struct mod_2<Z> {
        N operator () (const Z &a);
    };

    template <GroupNumber Exp>
    struct pow<N, Exp> {
        N operator () (const N &x, const Exp &y);
    };

    template <GroupNumber Exp>
    struct pow<Z, Exp> {
        Z operator () (const Z &x, const Exp &y);
    };

    template <GroupNumber Exp> struct pow_mod<N, Exp, N> {
        N operator () (const N &x, const Exp &y, const nonzero<N> &z);
    };

    template <GroupNumber Exp> struct pow_mod<Z, Exp, N> {
        N operator () (const Z &x, const Exp &y, const nonzero<N> &z);
    };

    template <> struct convert<N, Z> {
        N operator () (const Z &) const;
    };

    template <> struct convert<Z, N> {
        Z operator () (const N &) const;
    };

    // conversions with built-in types.
    // in general, conversions throw if one number is outside the range of another.
    template <std::integral I> struct convert<N, I> {
        N operator () (I) const;
    };

    template <std::integral I> struct convert<Z, I> {
        Z operator () (I) const;
    };

    template <std::integral I> struct convert<I, N> {
        I operator () (const N &) const;
    };

    template <std::integral I> struct convert<I, Z> {
        I operator () (const Z &) const;
    };

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    struct convert<N, endian_arithmetic<Order, T, n_bits, Align>> {
        N operator () (const endian_arithmetic<Order, T, n_bits, Align> &) const;
    };

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    struct convert<Z, endian_arithmetic<Order, T, n_bits, Align>> {
        Z operator () (const endian_arithmetic<Order, T, n_bits, Align> &) const;
    };

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    struct convert<endian_arithmetic<Order, T, n_bits, Align>, N> {
        endian_arithmetic<Order, T, n_bits, Align> operator () (const N &) const;
    };

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    struct convert<endian_arithmetic<Order, T, n_bits, Align>, Z> {
        endian_arithmetic<Order, T, n_bits, Align> operator () (const Z &) const;
    };

    template <endian r, negativity neg, Word word>
    struct convert<number::Z_bytes<r, neg, word>, Z> {
        number::Z_bytes<r, neg, word> operator () (const Z &) const;
    };

    template <endian r, negativity neg, Word word>
    struct convert<Z, number::Z_bytes<r, neg, word>> {
        Z operator () (const number::Z_bytes<r, neg, word> &) const;
    };

    template <endian r, negativity neg, Word word>
    struct convert<number::Z_bytes<r, neg, word>, N> {
        number::Z_bytes<r, neg, word> operator () (const N &) const;
    };

    template <endian r, negativity neg, Word word>
    struct convert<N, number::Z_bytes<r, neg, word>> {
        N operator () (const number::Z_bytes<r, neg, word> &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct convert<Z, number::bounded<is_signed, r, size, word>> {
        Z operator () (const number::bounded<is_signed, r, size, word> &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct convert<number::bounded<is_signed, r, size, word>, N> {
        number::bounded<is_signed, r, size, word> operator () (const N &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct convert<number::bounded<is_signed, r, size, word>, Z> {
        number::bounded<is_signed, r, size, word> operator () (const Z &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct convert<N, number::bounded<is_signed, r, size, word>> {
        N operator () (const number::bounded<is_signed, r, size, word> &) const;
    };

    template <> struct convert<N, dec_uint> {
        N operator () (const dec_uint &) const;
    };

    template <hex_case zz> struct convert<N, hex::uint<zz>> {
        N operator () (const hex::uint<zz> &) const;
    };

    template <> struct convert<Z, dec_int> {
        Z operator () (const dec_int &) const;
    };

    template <> struct convert<Z, dec_uint> {
        Z operator () (const dec_int &) const;
    };

    template <> struct convert<dec_uint, Z> {
        dec_uint operator () (const Z &) const;
    };

    template <> struct convert<dec_int, Z> {
        dec_int operator () (const Z &) const;
    };

    template <negativity neg, hex_case zz> struct convert<hex::integer<neg, zz>, Z> {
        hex::integer<neg, zz> operator () (const Z &) const;
    };

    template <negativity neg, hex_case zz> struct convert<Z, hex::integer<neg, zz>> {
        Z operator () (const hex::integer<neg, zz> &) const;
    };

    // convert between any two types of Z_bytes
    template <endian ToEndian, negativity ToNeg, Word ToWord, endian FromEndian, negativity FromNeg, Word FromWord>
    requires Unsame<number::Z_bytes<ToEndian, ToNeg, ToWord>, number::Z_bytes<FromEndian, FromNeg, FromWord>>
    struct convert<number::Z_bytes<ToEndian, ToNeg, ToWord>, number::Z_bytes<FromEndian, FromNeg, FromWord>> {
        number::Z_bytes<ToEndian, ToNeg, ToWord> operator () (const number::Z_bytes<FromEndian, FromNeg, FromWord> &from) const;
    };

    // convert between any bounded types.
    template <bool a, endian r, size_type x, Word w, bool b, endian o, size_type y, Word u>
    requires Unsame<number::bounded<a, r, x, w>, number::bounded<b, o, y, u>>
    struct convert<number::bounded<a, r, x, w>, number::bounded<b, o, y, u>> {
        constexpr number::bounded<a, r, x, w> operator () (const number::bounded<b, o, y, u> &) const;
    };

    // Z_bytes <=> bounded
    template <bool is_signed, endian to_r, size_type to_size, Word to_word, endian from_r, negativity neg, Word from_word>
    struct convert<number::bounded<is_signed, to_r, to_size, to_word>, number::Z_bytes<from_r, neg, from_word>> {
        number::bounded<is_signed, to_r, to_size, to_word> operator () (const number::Z_bytes<from_r, neg, from_word> &) const;
    };

    template <endian to_r, negativity neg, Word to_word, bool is_signed, endian from_r, size_type size, Word from_word>
    struct convert<number::Z_bytes<to_r, neg, to_word>, number::bounded<is_signed, from_r, size, from_word>> {
        number::Z_bytes<to_r, neg, to_word> operator () (const number::bounded<is_signed, from_r, size, from_word> &) const;
    };

    // Z_bytes <=> endian
    template <endian to_r, negativity neg, Word to_word, endian o, std::integral T, size_type n_bits>
    struct convert<number::Z_bytes<to_r, neg, to_word>, endian_arithmetic<o, T, n_bits, alignment::no>> {
        number::Z_bytes<to_r, neg, to_word> operator () (const endian_arithmetic<o, T, n_bits, alignment::no> &ear) const;
    };

    template <endian o, std::integral T, size_type n_bits, endian FromEndian, negativity FromNeg, Word FromWord>
    struct convert<endian_arithmetic<o, T, n_bits, alignment::no>, number::Z_bytes<FromEndian, FromNeg, FromWord>> {
        endian_arithmetic<o, T, n_bits, alignment::no> operator () (const number::Z_bytes<FromEndian, FromNeg, FromWord> &from) const;
    };

    // bounded <=> endian
    template <bool is_signed, endian r, size_type size, Word word, endian o, std::integral T, size_type n_bits>
    struct convert<endian_arithmetic<o, T, n_bits, alignment::no>, number::bounded<is_signed, r, size, word>> {
        constexpr endian_arithmetic<o, T, n_bits, alignment::no>
        operator () (const number::bounded<is_signed, r, size, word> &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word, endian o, std::integral T, size_type n_bits>
    struct convert<number::bounded<is_signed, r, size, word>, endian_arithmetic<o, T, n_bits, alignment::no>> {
        constexpr number::bounded<is_signed, r, size, word> operator () (const endian_arithmetic<o, T, n_bits, alignment::no> &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word, std::integral I>
    struct convert<number::bounded<is_signed, r, size, word>, I> {
        constexpr number::bounded<is_signed, r, size, word> operator () (const I &) const;
    };

    template <std::integral I, bool is_signed, endian r, size_type size, Word word>
    struct convert<I, number::bounded<is_signed, r, size, word>> {
        constexpr I operator () (const number::bounded<is_signed, r, size, word> &) const;
    };

    template <endian r, negativity neg, Word word, std::integral I>
    struct convert<number::Z_bytes<r, neg, word>, I> {
        number::Z_bytes<r, neg, word> operator () (const I &) const;
    };

    template <std::integral I, endian r, negativity neg, Word word>
    struct convert<I, number::Z_bytes<r, neg, word>> {
        I operator () (const number::Z_bytes<r, neg, word> &) const;
    };

    template <> struct convert<dec_uint, dec_int> {
        dec_uint operator () (const dec_int &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct size_in_base<number::bounded<is_signed, r, size, word>, 2> {
        constexpr size_type operator () (const number::bounded<is_signed, r, size, word> &);
    };

    template <endian r, Word word>
    struct size_in_base<N_bytes<r, word>, 2> {
        size_type operator () (const N_bytes<r, word> &);
    };

    template <endian r, negativity neg, Word word>
    struct size_in_base<number::Z_bytes<r, neg, word>, 2> {
        size_type operator () (const number::Z_bytes<r, neg, word> &);
    };

    template <> struct size_in_base<N, 2> {
        size_type operator () (const N &);
    };

    template <> struct size_in_base<Z, 2> {
        size_type operator () (const Z &);
    };

    template <> struct size_in_base<dec_uint, 2> {
        size_type operator () (const dec_uint &);
    };

    template <> struct size_in_base<dec_int, 2> {
        size_type operator () (const dec_int &);
    };

    template<negativity neg, hex_case zz>
    struct size_in_base<hex::integer<neg, zz>, 2> {
        size_type operator () (const hex::integer<neg, zz> &);
    };

    template <endian r, negativity neg, Word word>
    struct is_zero<number::Z_bytes<r, neg, word>> {
        bool operator () (const number::Z_bytes<r, neg, word> &);
    };

    template <endian r, Word word>
    struct is_negative<N_bytes<r, word>> {
        bool operator () (const N_bytes<r, word> &);
    };

    template <endian r, Word word>
    struct is_negative<Z_bytes<r, word>> {
        bool operator () (const Z_bytes<r, word> &x);
    };

    template <endian r, Word word>
    struct is_negative<Z_bytes_BC<r, word>> {
        bool operator () (const Z_bytes_BC<r, word> &x);
    };

    template <endian r, Word word>
    struct is_positive<N_bytes<r, word>> {
        bool operator () (const N_bytes<r, word> &x);
    };

    template <endian r, Word word>
    struct is_positive<Z_bytes<r, word>> {
        bool operator () (const Z_bytes<r, word> &);
    };

    template <endian r, Word word>
    struct is_positive<Z_bytes_BC<r, word>> {
        bool operator () (const Z_bytes_BC<r, word> &);
    };

    template <endian r, Word word>
    struct is_positive_zero<Z_bytes_BC<r, word>> {
        bool operator () (const Z_bytes_BC<r, word> &);
    };

    template <endian r, Word word>
    struct is_negative_zero<Z_bytes_BC<r, word>> {
        bool operator () (const Z_bytes_BC<r, word> &);
    };

    template <endian r, Word word>
    struct abs<N_bytes<r, word>> {
        N_bytes<r, word> operator () (const N_bytes<r, word> &);
    };

    template <endian r, Word word>
    struct abs<Z_bytes<r, word>> {
        N_bytes<r, word> operator () (const Z_bytes<r, word> &);
    };

    template <endian r, Word word>
    struct abs<Z_bytes_BC<r, word>> {
        Z_bytes_BC<r, word> operator () (const Z_bytes_BC<r, word> &);
    };

    template <endian r, negativity neg, Word word>
    struct times<Zb<r, neg, word>, Zb<r, neg, word>> {
        Zb<r, neg, word> operator ()
        (const Zb<r, neg, word> &a, const Zb<r, neg, word> &b);

        nonzero<Zb<r, neg, word>> operator ()
        (const nonzero<Zb<r, neg, word>> &a, const nonzero<Zb<r, neg, word>> &b);
    };

    template <endian r, negativity neg, Word word>
    struct inverse<plus<Zb<r, neg, word>>, Zb<r, neg, word>> {
        Zb<r, neg, word> operator () (const Zb<r, neg, word> &a, const Zb<r, neg, word> &b) {
            return b - a;
        }
    };

    template <endian r, Word word>
    struct divmod<N_bytes<r, word>, N_bytes<r, word>> {
        division<N_bytes<r, word>, N_bytes<r, word>> operator ()
        (const N_bytes<r, word> &a, const nonzero<N_bytes<r, word>> &b);
    };

    template <endian r, Word word>
    struct divmod<Z_bytes<r, word>, N_bytes<r, word>> {
        division<Z_bytes<r, word>, N_bytes<r, word>> operator ()
        (const Z_bytes<r, word> &a, const nonzero<N_bytes<r, word>> &b);
    };

    template <endian r, Word word>
    struct divmod<Z_bytes<r, word>, Z_bytes<r, word>> {
        division<Z_bytes<r, word>, N_bytes<r, word>> operator ()
        (const Z_bytes<r, word> &a, const nonzero<Z_bytes<r, word>> &b);
    };

    template <endian r, Word word>
    struct divmod<Z_bytes_BC<r, word>, Z_bytes_BC<r, word>> {
        division<Z_bytes_BC<r, word>, Z_bytes_BC<r, word>> operator ()
        (const Z_bytes_BC<r, word> &a, const nonzero<Z_bytes_BC<r, word>> &b);
    };

    template <endian r, Word word>
    struct sign<N_bytes<r, word>> {
        math::sign operator () (const N_bytes<r, word> &);
    };

    template <endian r, negativity neg, Word word>
    struct sign<Zb<r, neg, word>> {
        math::sign operator () (const Zb<r, neg, word> &);
    };

    template <endian r, Word word>
    struct bit_xor<N_bytes<r, word>> {
        N_bytes<r, word> operator () (const N_bytes<r, word> &a, const N_bytes<r, word> &b);
    };

    template <endian r, Word word>
    struct bit_not<N_bytes<r, word>> {
        math::Z_bytes<r, word> operator () (const N_bytes<r, word> &n);
    };

    template <endian r, Word word>
    struct bit_xor<math::Z_bytes<r, word>> {
        math::Z_bytes<r, word> operator () (const math::Z_bytes<r, word> &a, const math::Z_bytes<r, word> &b);
    };

    template <endian r, Word word>
    struct bit_xor<N_bytes<r, word>, math::Z_bytes<r, word>> {
        math::Z_bytes<r, word> operator () (const N_bytes<r, word> &, const math::Z_bytes<r, word> &);
    };

    template <endian r, Word word>
    struct bit_xor<math::Z_bytes<r, word>, N_bytes<r, word>> {
        math::Z_bytes<r, word> operator () (const math::Z_bytes<r, word> &, const N_bytes<r, word> &);
    };

    template <endian r, Word word>
    struct bit_xor<math::Z_bytes_BC<r, word>> {
        math::Z_bytes_BC<r, word> operator () (const math::Z_bytes_BC<r, word> &, const math::Z_bytes_BC<r, word> &);
    };

    template <endian r, Word word>
    struct bit_not<math::Z_bytes_BC<r, word>> {
        math::Z_bytes_BC<r, word> operator () (const math::Z_bytes_BC<r, word> &);
    };

    // N_bytes and Z_bytes (two's) will use the default mul_2_pow but
    // Z_bytes_BC will not because it does not satisfy bit_number.
    template <endian r, Word word>
    struct mul_2_pow<math::Z_bytes_BC<r, word>> {
        math::Z_bytes_BC<r, word> operator () (const math::Z_bytes_BC<r, word> &, uint32 u);
    };

    template <endian r, Word word>
    struct mod_2<math::N_bytes<r, word>> {
        math::N_bytes<r, word> operator () (const math::N_bytes<r, word> &x);
    };

    template <endian r, Word word>
    struct mod_2<math::Z_bytes_BC<r, word>> {
        math::Z_bytes_BC<r, word> operator () (const math::Z_bytes_BC<r, word> &x);
    };

    template <endian r, Word word>
    struct mod_2<math::Z_bytes<r, word>> {
        math::Z_bytes<r, word> operator () (const math::Z_bytes<r, word> &x);
    };

    template <endian r, Word word>
    struct bit_or<math::Z_bytes_BC<r, word>> {
        math::Z_bytes_BC<r, word> operator () (const math::Z_bytes_BC<r, word> &a, const math::Z_bytes_BC<r, word> &b);
    };

    template <endian r, Word word>
    struct bit_and<math::Z_bytes_BC<r, word>> {
        math::Z_bytes_BC<r, word> operator () (const math::Z_bytes_BC<r, word> &a, const math::Z_bytes_BC<r, word> &b);
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct digit<number::bounded<is_signed, r, size, word>> {
        constexpr size_type operator () (const number::bounded<is_signed, r, size, word> &, int32 i);
    };

    template <endian r, Word word>
    struct digit<N_bytes<r, word>> {
        bool operator () (const N_bytes<r, word> &, int32);
    };

    template <endian r, negativity neg, Word word>
    struct digit<number::Z_bytes<r, neg, word>> {
        bool operator () (const number::Z_bytes<r, neg, word> &, int32 i);
    };

    template <negativity neg, hex_case zz>
    struct digit<hex::integer<neg, zz>> {
        bool operator () (const hex::integer<neg, zz> &, int32 i) const;
    };

    template <> struct digit<dec_uint> {
        size_type operator () (const dec_uint &, int32 i);
    };

    template <> struct digit<dec_int> {
        size_type operator () (const dec_int &, int32 i);
    };

    template <bool is_signed, endian r, size_type size, Word word = byte>
    using nbound = number::bounded<is_signed, r, size, word>;

    template <bool is_signed, endian r, size_type size, Word word>
    struct times<nbound<is_signed, r, size, word>> {
        constexpr nbound<is_signed, r, size, word> operator ()
        (const nbound<is_signed, r, size, word> &a, const nbound<is_signed, r, size, word> &b) {
            return a * b;
        }

        constexpr nonzero<nbound<is_signed, r, size, word>> operator ()
        (const nonzero<nbound<is_signed, r, size, word>> &a, const nonzero<nbound<is_signed, r, size, word>> &b);
    };

    template <bool u, endian r, size_type x, Word word>
    struct inverse<plus<nbound<u, r, x, word>>, nbound<u, r, x, word>> {
        constexpr nbound<u, r, x, word> operator () (const nbound<u, r, x, word> &a, const nbound<u, r, x, word> &b);
    };

    template <endian r, size_type x, Word word>
    struct abs<ubound<r, x, word>> {
        constexpr ubound<r, x, word> operator () (const ubound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct abs<bound<r, x, word>> {
        constexpr bound<r, x, word> operator () (const bound<r, x, word> &);
    };

    template <bool u, endian r, size_type x, Word word>
    struct quadrance<nbound<u, r, x, word>> {
        constexpr nbound<u, r, x, word> operator () (const nbound<u, r, x, word> &z) {
            return z * z;
        }
    };

    template <endian r, size_type x, Word word>
    struct sign<ubound<r, x, word>> {
        constexpr math::sign operator () (const ubound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct sign<bound<r, x, word>> {
        constexpr math::sign operator () (const bound<r, x, word> &);
    };

    template <bool u, endian r, size_type x, Word word>
    struct is_zero<nbound<u, r, x, word>> {
        constexpr bool operator () (const nbound<u, r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct is_negative<ubound<r, x, word>> {
        constexpr bool operator () (const ubound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct is_negative<bound<r, x, word>> {
        constexpr bool operator () (const bound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct is_positive<ubound<r, x, word>> {
        constexpr bool operator () (const ubound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct is_positive<bound<r, x, word>> {
        constexpr bool operator () (const bound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct divmod<ubound<r, x, word>, ubound<r, x, word>> {
        constexpr division<ubound<r, x, word>, ubound<r, x, word>>
        operator () (const ubound<r, x, word> &, const nonzero<ubound<r, x, word>> &);
    };

    template <endian r, size_type x, Word word>
    struct divmod<bound<r, x, word>, bound<r, x, word>> {
        constexpr division<bound<r, x, word>, bound<r, x, word>>
        operator () (const bound<r, x, word> &, const nonzero<bound<r, x, word>> &);
    };

    template <endian r, size_type x, Word word>
    struct divmod<bound<r, x, word>, ubound<r, x, word>> {
        constexpr division<ubound<r, x, word>, ubound<r, x, word>>
        operator () (const bound<r, x, word> &, const nonzero<ubound<r, x, word>> &);
    };

    template <bool a, endian r, size_type x, Word word>
    struct bit_xor<nbound<a, r, x, word>, nbound<a, r, x, word>> {
        constexpr nbound<a, r, x, word> operator () (
            const nbound<a, r, x, word> &m,
            const nbound<a, r, x, word> &n) {
            nbound<a, r, x, word> result;
            arithmetic::bit_xor<word> (result.begin (), result.end (), m.begin (), n.begin ());
            return result;
        }
    };

    template <bool a, endian r, size_type x, Word word>
    struct bit_not<nbound<a, r, x, word>> {
        constexpr nbound<a, r, x, word> operator () (const nbound<a, r, x, word> &m) {
            nbound<a, r, x, word> result;
            arithmetic::bit_negate<word> (result.begin (), result.end (), m.begin ());
            return result;
        }
    };

    template <bool a, bool b, endian r, size_type x, Word word>
    struct plus_mod<nbound<a, r, x, word>, nbound<b, r, x, word>, ubound<r, x, word>> {
        constexpr ubound<r, x, word> operator () (
            const nbound<a, r, x, word> &,
            const nbound<b, r, x, word> &,
            const nonzero<ubound<r, x, word>> &);
    };

    template <bool a, endian r, size_type x, Word word>
    struct square_mod<nbound<a, r, x, word>, ubound<r, x, word>> {
        constexpr ubound<r, x, word> operator () (
            const nbound<a, r, x, word> &,
            const nonzero<ubound<r, x, word>> &);
    };

    template <bool a, bool b, endian r, size_type x, Word word>
    struct times_mod<nbound<a, r, x, word>, nbound<b, r, x, word>, ubound<r, x, word>> {
        constexpr ubound<r, x, word> operator () (
            const nbound<a, r, x, word> &,
            const nbound<b, r, x, word> &,
            const nonzero<ubound<r, x, word>> &);
    };

    template <endian r, size_type x, Word word>
    struct div_2_pow<ubound<r, x, word>> {
        constexpr ubound<r, x, word> operator () (const ubound<r, x, word> &, uint32 exp);
    };

    template <endian r, size_type x, Word word>
    struct mod_2<ubound<r, x, word>> {
        constexpr ubound<r, x, word> operator () (const ubound<r, x, word> &);
    };

    template <endian r, size_type x, Word word>
    struct div_2_pow<bound<r, x, word>> {
        constexpr bound<r, x, word> operator () (const bound<r, x, word> &, uint32 exp);
    };

    template <endian r, size_type x, Word word>
    struct mod_2<bound<r, x, word>> {
        constexpr bound<r, x, word> operator () (const bound<r, x, word> &);
    };

}

namespace data::math::def {

    template <> struct sign<dec_uint> {
        math::sign operator () (const dec_uint &);
    };

    template <> struct sign<dec_int> {
        math::sign operator () (const dec_int &);
    };

    template <hex_case zz> struct sign<hex::uint<zz>> {
        math::sign operator () (const hex::uint<zz> &);
    };

    template <hex_case zz> struct sign<hex::int2<zz>> {
        math::sign operator () (const hex::int2<zz> &);
    };

    template <hex_case zz> struct sign<hex::intBC<zz>> {
        math::sign operator () (const hex::intBC<zz> &);
    };

    template <> struct abs<dec_uint> {
        dec_uint operator () (const dec_uint &);
    };

    template <> struct abs<dec_int> {
        dec_uint operator () (const dec_int &);
    };

    template <hex_case zz> struct abs<hex::uint<zz>> {
        hex::uint<zz> operator () (const hex::uint<zz> &);
    };

    template <hex_case zz> struct abs<hex::int2<zz>> {
        hex::uint<zz> operator () (const hex::int2<zz> &);
    };

    template <hex_case zz> struct abs<hex::intBC<zz>> {
        hex::intBC<zz> operator () (const hex::intBC<zz> &);
    };

    template <> struct times<dec_int> {
        dec_int operator () (const dec_int &, const dec_int &);
        nonzero<dec_int> operator () (const nonzero<dec_int> &, const nonzero<dec_int> &);
    };

    template <negativity c, hex_case zz> struct times<hex::integer<c, zz>> {
        hex::integer<c, zz> operator () (const hex::integer<c, zz> &, const hex::integer<c, zz> &);
        nonzero<hex::integer<c, zz>> operator () (const nonzero<hex::integer<c, zz>> &, const nonzero<hex::integer<c, zz>> &);
    };

    template <> struct is_zero<dec_uint> {
        bool operator () (const dec_uint &);
    };

    template <> struct is_negative<dec_uint> {
        bool operator () (const dec_uint &);
    };

    template <> struct is_positive<dec_uint> {
        bool operator () (const dec_uint &);
    };

    template <> struct is_zero<dec_int> {
        bool operator () (const dec_int &);
    };

    template <> struct is_negative<dec_int> {
        bool operator () (const dec_int &);
    };

    template <> struct is_positive<dec_int> {
        bool operator () (const dec_int &);
    };

    template <hex_case zz> struct is_zero<hex::uint<zz>> {
        bool operator () (const hex::uint<zz> &);
    };

    template <hex_case zz> struct is_zero<hex::int2<zz>> {
        bool operator () (const hex::int2<zz> &);
    };

    template <hex_case zz> struct is_zero<hex::intBC<zz>> {
        bool operator () (const hex::intBC<zz> &);
    };

    template <hex_case zz> struct is_negative<hex::uint<zz>> {
        bool operator () (const hex::uint<zz> &);
    };

    template <hex_case zz> struct is_negative<hex::int2<zz>> {
        bool operator () (const hex::int2<zz> &);
    };

    template <hex_case zz> struct is_negative<hex::intBC<zz>> {
        bool operator () (const hex::intBC<zz> &);
    };

    template <negativity c, hex_case zz> struct is_positive<hex::integer<c, zz>> {
        bool operator () (const hex::integer<c, zz> &);
    };

    template <hex_case cx> struct is_positive_zero<hex::intBC<cx>> {
        bool operator () (const hex::intBC<cx> &);
    };

    template <hex_case cx> struct is_negative_zero<hex::intBC<cx>> {
        bool operator () (const hex::intBC<cx> &);
    };

    template <> struct divmod<dec_uint, dec_uint> {
        division<dec_uint, dec_uint> operator () (const dec_uint &, const nonzero<dec_uint> &);
    };

    template <> struct divmod<dec_int, dec_int> {
        division<dec_int, dec_uint> operator () (const dec_int &, const nonzero<dec_int> &);
    };

    template <> struct divmod<dec_int, dec_uint> {
        division<dec_int, dec_uint> operator () (const dec_int &, const nonzero<dec_uint> &);
    };

    template <hex_case zz> struct divmod<hex::uint<zz>, hex::uint<zz>> {
        division<hex::uint<zz>, hex::uint<zz>> operator () (const hex::uint<zz> &, const nonzero<hex::uint<zz>> &);
    };

    template <hex_case zz> struct divmod<hex::int2<zz>, hex::int2<zz>> {
        division<hex::int2<zz>, hex::uint<zz>> operator () (const hex::int2<zz> &, const nonzero<hex::int2<zz>> &);
    };

    template <hex_case zz> struct divmod<hex::int2<zz>, hex::uint<zz>> {
        division<hex::int2<zz>, hex::uint<zz>> operator () (const hex::int2<zz> &, const nonzero<hex::uint<zz>> &);
    };

    template <hex_case zz> struct divmod<hex::intBC<zz>, hex::intBC<zz>> {
        division<hex::intBC<zz>, hex::intBC<zz>> operator () (const hex::intBC<zz> &, const nonzero<hex::intBC<zz>> &);
    };

    // We have special cases for converting from string to N.
    template <> struct divmod<dec_uint, int> {
        division<dec_uint, unsigned int> operator () (const dec_uint &, const nonzero<int> &);
    };

    template <> struct divmod<dec_int, int> {
        division<dec_int, unsigned int> operator () (const dec_int &, const nonzero<int> &);
    };

    template <hex_case zz> struct divmod<hex::uint<zz>, int> {
        division<hex::uint<zz>, unsigned int> operator () (const hex::uint<zz> &, const nonzero<int> &);
    };

    template <hex_case zz> struct divmod<hex::int2<zz>, int> {
        division<hex::int2<zz>, unsigned int> operator () (const hex::int2<zz> &, const nonzero<int> &);
    };

    template <hex_case zz> struct divmod<hex::intBC<zz>, int> {
        division<hex::intBC<zz>, int> operator () (const hex::intBC<zz> &, const nonzero<int> &);
    };

    template <> struct bit_xor<dec_uint> {
        dec_uint operator () (const dec_uint &a, const dec_uint &b);
    };

    template <> struct bit_xor<dec_int> {
        dec_int operator () (const dec_int &a, const dec_int &b);
    };

    template <hex_case zz> struct bit_xor<hex::uint<zz>> {
        hex::uint<zz> operator () (const hex::uint<zz> &a, const hex::uint<zz> &b);
    };

    template <hex_case zz> struct bit_xor<hex::int2<zz>> {
        hex::int2<zz> operator () (const hex::int2<zz> &a, const hex::int2<zz> &b);
    };

    template <hex_case zz> struct bit_not<hex::intBC<zz>> {
        hex::intBC<zz> operator () (const hex::intBC<zz> &);
    };

    template <hex_case zz> struct bit_xor<hex::intBC<zz>> {
        hex::intBC<zz> operator () (const hex::intBC<zz> &, const hex::intBC<zz> &);
    };

    template <negativity neg, hex_case zz> struct mul_2_pow<hex::integer<neg, zz>> {
        hex::integer<neg, zz> operator () (const hex::integer<neg, zz> &, uint32 u);
    };

    template <> struct div_2_pow<dec_uint> {
        dec_uint operator () (const dec_uint &a, uint32 exp);
    };

    template <> struct div_2_pow<dec_int> {
        dec_int operator () (const dec_int &a, uint32 exp);
    };

    template <> struct mod_2<dec_uint> {
        dec_uint operator () (const dec_uint &a);
    };

    template <> struct mod_2<dec_int> {
        dec_int operator () (const dec_int &a);
    };

    template <hex_case zz> struct div_2_pow<hex::uint<zz>> {
        hex::uint<zz> operator () (const hex::uint<zz> &, uint32 exp);
    };

    template <hex_case zz> struct mod_2<hex::uint<zz>> {
        hex::uint<zz> operator () (const hex::uint<zz> &);
    };

    template <hex_case zz> struct div_2_pow<hex::int2<zz>> {
        hex::int2<zz> operator () (const hex::int2<zz> &, uint32 exp);
    };

    template <hex_case zz> struct mod_2<hex::int2<zz>> {
        hex::int2<zz> operator () (const hex::int2<zz> &);
    };

    template <hex_case zz> struct div_2_pow<hex::intBC<zz>> {
        hex::intBC<zz> operator () (const hex::intBC<zz> &, uint32 exp);
    };

    template <hex_case zz> struct mod_2<hex::intBC<zz>> {
        hex::intBC<zz> operator () (const hex::intBC<zz> &);
    };

    template <negativity c, hex_case z, negativity n, hex_case zz>
    requires Unsame<hex::integer<c, z>, hex::integer<n, zz>>
    struct convert<hex::integer<c, z>, hex::integer<n, zz>> {
        hex::integer<c, z> operator () (const hex::integer<n, zz> &) const;
    };

    template <negativity neg, hex_case zz>
    struct convert<dec_int, hex::integer<neg, zz>> {
        dec_int operator () (const hex::integer<neg, zz> &) const;
    };

}

namespace data::math::number {

    template <> struct increment<dec_uint> {
        nonzero<dec_uint> operator () (const dec_uint &);
    };

    template <> struct decrement<dec_uint> {
        dec_uint operator () (const nonzero<dec_uint> &);
        dec_uint operator () (const dec_uint &);
    };

    template <> struct increment<dec_int> {
        dec_int operator () (const dec_int &);
    };

    template <> struct decrement<dec_int> {
        dec_int operator () (const dec_int &);
    };

    template <hex_case zz> struct increment<hex::uint<zz>> {
        nonzero<hex::uint<zz>> operator () (const hex::uint<zz> &);
    };

    template <hex_case zz> struct decrement<hex::uint<zz>> {
        hex::uint<zz> operator () (const nonzero<hex::uint<zz>> &);
        hex::uint<zz> operator () (const hex::uint<zz> &);
    };

    template <negativity c, hex_case zz> struct increment<hex::integer<c, zz>> {
        hex::integer<c, zz> operator () (const hex::integer<c, zz> &);
    };

    template <negativity c, hex_case zz> struct decrement<hex::integer<c, zz>> {
        hex::integer<c, zz> operator () (const hex::integer<c, zz> &);
    };

    template <negativity neg, hex_case zz>
    bool sign_bit_set (const hex::integer<neg, zz> &x);

    template <hex_case cx>
    bool is_minimal (const hex::uint<cx> &);

    template <hex_case cx>
    bool is_minimal (const hex::int2<cx> &);

    template <hex_case cx>
    bool is_minimal (const hex::intBC<cx> &);

    template <hex_case cx>
    size_type minimal_size (const hex::uint<cx> &);

    template <hex_case cx>
    size_type minimal_size (const hex::int2<cx> &);

    template <hex_case cx>
    size_type minimal_size (const hex::intBC<cx> &);

    template <negativity neg, hex_case zz>
    hex::integer<neg, zz> extend (const hex::integer<neg, zz> &x, size_type size);

    template <hex_case cx>
    hex::uint<cx> trim (const hex::uint<cx> &);

    template <hex_case cx>
    hex::int2<cx> trim (const hex::int2<cx> &);

    template <hex_case cx>
    hex::intBC<cx> trim (const hex::intBC<cx> &);

}

#if DATA_CRYPTO
namespace CryptoPP {
    struct Z;
    using data::size_type;

    std::ostream &operator << (std::ostream &o, const Z &n);

    std::istream &operator >> (std::istream &i, Z &z);

    bool operator == (const Z &, const Z &);

    std::strong_ordering operator <=> (const Z &, const Z &);

    template <std::integral I> bool operator == (const Z &, I);

    template <std::integral I> std::strong_ordering operator <=> (const Z &, I);

    Z &operator ++ (Z &);
    Z &operator -- (Z &);

    Z operator ++ (Z &, int);
    Z operator -- (Z &, int);

    Z operator ~ (const Z &);

    Z operator | (const Z &, const Z &);
    Z operator & (const Z &, const Z &);
    Z operator ^ (const Z &, const Z &);

    Z operator << (const Z &, size_type);
    Z operator >> (const Z &, size_type);

    Z &operator &= (Z &, const Z &);
    Z &operator |= (Z &, const Z &);
    Z &operator ^= (Z &, const Z &);

    template <std::integral I> Z &operator &= (Z &, I);
    template <std::integral I> Z &operator |= (Z &, I);
    template <std::integral I> Z &operator ^= (Z &, I);

    Z &operator <<= (Z &, size_type);
    Z &operator >>= (Z &, size_type);

    Z operator - (const Z &);

    Z operator + (const Z &, const Z &);
    Z operator - (const Z &, const Z &);
    Z operator * (const Z &, const Z &);

    template <std::integral I> Z operator + (const Z &, I);
    template <std::integral I> Z operator - (const Z &, I);
    template <std::integral I> Z operator * (const Z &, I);

    Z operator / (const Z &, const Z &);

    template <std::integral I> Z operator / (const Z &, I);

    Z operator % (const Z &, const Z &);

    template <std::integral I> I operator % (const Z &, I);

    Z &operator += (Z &, const Z &);
    Z &operator -= (Z &, const Z &);
    Z &operator *= (Z &, const Z &);
    Z &operator /= (Z &, const Z &);
    Z &operator %= (Z &, const Z &);

    template <std::integral I> Z &operator += (Z &, I);
    template <std::integral I> Z &operator -= (Z &, I);
    template <std::integral I> Z &operator *= (Z &, I);
    template <std::integral I> Z &operator /= (Z &, I);
    template <std::integral I> Z &operator %= (Z &, I);

    using data::Word;
    using data::negativity;
    using data::endian;
    using data::math::number::bounded;
    using data::math::number::Z_bytes;

    bool operator == (const Z &, const data::Z &);

    std::strong_ordering operator <=> (const Z &, const data::Z &);

    template <bool is_signed, endian r, size_type size, Word word>
    bool operator == (const Z &, const bounded<is_signed, r, size, word> &);

    template <bool is_signed, endian r, size_type size, Word word>
    std::strong_ordering operator <=> (const Z &, const bounded<is_signed, r, size, word> &);

    template <endian r, negativity neg, Word word>
    bool operator == (const Z &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    std::strong_ordering operator <=> (const Z &, const Z_bytes<r, neg, word> &);
}

namespace OpenSSL {
    struct Z;
    using data::size_type;

    std::ostream &operator << (std::ostream &o, const Z &n);

    std::istream &operator >> (std::istream &i, Z &z);

    bool operator == (const Z &, const Z &);

    std::strong_ordering operator <=> (const Z &, const Z &);

    template <std::integral I> bool operator == (const Z &, I);

    template <std::integral I> std::strong_ordering operator <=> (const Z &, I);

    Z &operator ++ (Z &);
    Z &operator -- (Z &);

    Z operator ++ (Z &, int);
    Z operator -- (Z &, int);

    Z operator ~ (const Z &);

    Z operator | (const Z &, const Z &);
    Z operator & (const Z &, const Z &);
    Z operator ^ (const Z &, const Z &);

    Z operator << (const Z &, int);
    Z operator >> (const Z &, int);

    Z &operator &= (Z &, const Z &);
    Z &operator |= (Z &, const Z &);
    Z &operator ^= (Z &, const Z &);

    template <std::integral I> Z &operator &= (Z &, I);
    template <std::integral I> Z &operator |= (Z &, I);
    template <std::integral I> Z &operator ^= (Z &, I);

    Z &operator <<= (Z &, int);
    Z &operator >>= (Z &, int);

    Z operator - (const Z &);

    Z operator + (const Z &, const Z &);
    Z operator - (const Z &, const Z &);
    Z operator * (const Z &, const Z &);

    template <std::integral I> Z operator + (const Z &, I);

    template <std::integral I> Z operator - (const Z &, I);

    template <std::integral I> Z operator * (const Z &, I);

    Z operator / (const Z &, const Z &);

    template <std::integral I> Z operator / (const Z &, I);

    Z operator % (const Z &, const Z &);

    template <std::integral I> I operator % (const Z &, I);

    Z &operator += (Z &, const Z &);
    Z &operator -= (Z &, const Z &);
    Z &operator *= (Z &, const Z &);
    Z &operator /= (Z &, const Z &);
    Z &operator %= (Z &, const Z &);

    template <std::integral I> Z &operator += (Z &, I);
    template <std::integral I> Z &operator -= (Z &, I);
    template <std::integral I> Z &operator *= (Z &, I);
    template <std::integral I> Z &operator /= (Z &, I);
    template <std::integral I> Z &operator %= (Z &, I);

    using data::Word;
    using data::negativity;
    using data::endian;
    using data::math::number::bounded;
    using data::math::number::Z_bytes;

    bool operator == (const Z &, const data::Z &);

    std::strong_ordering operator <=> (const Z &, const data::Z &);

    template <bool is_signed, endian r, size_type size, Word word>
    bool operator == (const Z &, const bounded<is_signed, r, size, word> &);

    template <bool is_signed, endian r, size_type size, Word word>
    std::strong_ordering operator <=> (const Z &, const bounded<is_signed, r, size, word> &);

    template <endian r, negativity neg, Word word>
    bool operator == (const Z &, const Z_bytes<r, neg, word> &);

    template <endian r, negativity neg, Word word>
    std::strong_ordering operator <=> (const Z &, const Z_bytes<r, neg, word> &);
}

namespace data {
    template <> struct make_signed<CryptoPP::Z> {
        using type = CryptoPP::Z;
    };

    template <> struct make_signed<OpenSSL::Z> {
        using type = OpenSSL::Z;
    };
}

namespace data::math::def {

    template <> struct abs<CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &);
    };

    template <> struct divmod<CryptoPP::Z, CryptoPP::Z> {
        division<CryptoPP::Z, CryptoPP::Z> operator () (const CryptoPP::Z &a, const nonzero<CryptoPP::Z> &b);
    };

    template <> struct identity<plus<CryptoPP::Z>, CryptoPP::Z> {
        CryptoPP::Z operator () ();
    };

    template <> struct inverse<plus<CryptoPP::Z>, CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &a, const CryptoPP::Z &b);
    };

    template <> struct identity<times<CryptoPP::Z>, CryptoPP::Z> {
        CryptoPP::Z operator () ();
    };

    template <> struct bit_xor<CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &, const CryptoPP::Z &);
    };

    template <> struct div_2_pow<CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &a, uint32);
    };

    template <> struct mod_2<CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &a);
    };

    template <> struct pow_mod<CryptoPP::Z, CryptoPP::Z, CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &x, const CryptoPP::Z &y, const nonzero<CryptoPP::Z> &z);
    };

    template <> struct abs<OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &);
    };

    template <> struct divmod<OpenSSL::Z, OpenSSL::Z> {
        division<OpenSSL::Z, OpenSSL::Z> operator () (const OpenSSL::Z &a, const nonzero<OpenSSL::Z> &b);
    };

    template <> struct identity<plus<OpenSSL::Z>, OpenSSL::Z> {
        OpenSSL::Z operator () ();
    };

    template <> struct inverse<plus<OpenSSL::Z>, OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &a, const OpenSSL::Z &b);
    };

    template <> struct identity<times<OpenSSL::Z>, OpenSSL::Z> {
        OpenSSL::Z operator () ();
    };

    template <> struct bit_xor<OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &, const OpenSSL::Z &);
    };

    template <> struct div_2_pow<OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &a, uint32);
    };

    template <> struct mod_2<OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &a);
    };

    template <> struct pow<OpenSSL::Z, OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &x, const OpenSSL::Z &y);
    };

    template <> struct pow_mod<OpenSSL::Z, OpenSSL::Z, OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &x, const OpenSSL::Z &y, const nonzero<OpenSSL::Z> &z);
    };

    template <> struct size_in_base<CryptoPP::Z, 2> {
        size_type operator () (const CryptoPP::Z &);
    };

    template <> struct size_in_base<OpenSSL::Z, 2> {
        size_type operator () (const OpenSSL::Z &);
    };

    template <> struct convert<CryptoPP::Z, OpenSSL::Z> {
        CryptoPP::Z operator () (const OpenSSL::Z &) const;
    };

    template <> struct convert<OpenSSL::Z, CryptoPP::Z> {
        OpenSSL::Z operator () (const CryptoPP::Z &) const;
    };

    template <> struct convert<CryptoPP::Z, Z> {
        CryptoPP::Z operator () (const Z &) const;
    };

    template <> struct convert<Z, CryptoPP::Z> {
        Z operator () (const CryptoPP::Z &) const;
    };

    template <> struct convert<CryptoPP::Z, N> {
        CryptoPP::Z operator () (const N &) const;
    };

    template <> struct convert<N, CryptoPP::Z> {
        N operator () (const CryptoPP::Z &) const;
    };

    template <std::integral I> struct convert<CryptoPP::Z, I> {
        CryptoPP::Z operator () (I) const;
    };

    template <std::integral I> struct convert<I, CryptoPP::Z> {
        I operator () (const CryptoPP::Z &) const;
    };

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    struct convert<CryptoPP::Z, endian_arithmetic<Order, T, n_bits, Align>> {
        CryptoPP::Z operator () (const endian_arithmetic<Order, T, n_bits, Align> &) const;
    };

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    struct convert<endian_arithmetic<Order, T, n_bits, Align>, CryptoPP::Z> {
        endian_arithmetic<Order, T, n_bits, Align> operator () (const CryptoPP::Z &) const;
    };

    template <endian r, negativity neg, Word word>
    struct convert<number::Z_bytes<r, neg, word>, CryptoPP::Z> {
        number::Z_bytes<r, neg, word> operator () (const CryptoPP::Z &) const;
    };

    template <endian r, negativity neg, Word word>
    struct convert<CryptoPP::Z, number::Z_bytes<r, neg, word>> {
        CryptoPP::Z operator () (const number::Z_bytes<r, neg, word> &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct convert<CryptoPP::Z, number::bounded<is_signed, r, size, word>> {
        CryptoPP::Z operator () (const number::bounded<is_signed, r, size, word> &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct convert<number::bounded<is_signed, r, size, word>, CryptoPP::Z> {
        number::bounded<is_signed, r, size, word> operator () (const CryptoPP::Z &) const;
    };

    template <negativity neg, hex_case zz> struct convert<CryptoPP::Z, hex::integer<neg, zz>> {
        CryptoPP::Z operator () (const hex::integer<neg, zz> &) const;
    };

    template <> struct convert<OpenSSL::Z, Z> {
        OpenSSL::Z operator () (const Z &) const;
    };

    template <> struct convert<Z, OpenSSL::Z> {
        Z operator () (const OpenSSL::Z &) const;
    };

    template <> struct convert<OpenSSL::Z, N> {
        OpenSSL::Z operator () (const N &) const;
    };

    template <> struct convert<N, OpenSSL::Z> {
        N operator () (const OpenSSL::Z &) const;
    };

    template <std::integral I> struct convert<OpenSSL::Z, I> {
        OpenSSL::Z operator () (I) const;
    };

    template <std::integral I> struct convert<I, OpenSSL::Z> {
        I operator () (const OpenSSL::Z &) const;
    };

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    struct convert<OpenSSL::Z, endian_arithmetic<Order, T, n_bits, Align>> {
        OpenSSL::Z operator () (const endian_arithmetic<Order, T, n_bits, Align> &) const;
    };

    template <data::endian Order, class T, size_type n_bits, alignment Align>
    struct convert<endian_arithmetic<Order, T, n_bits, Align>, OpenSSL::Z> {
        endian_arithmetic<Order, T, n_bits, Align> operator () (const OpenSSL::Z &) const;
    };

    template <endian r, negativity neg, Word word>
    struct convert<number::Z_bytes<r, neg, word>, OpenSSL::Z> {
        number::Z_bytes<r, neg, word> operator () (const OpenSSL::Z &) const;
    };

    template <endian r, negativity neg, Word word>
    struct convert<OpenSSL::Z, number::Z_bytes<r, neg, word>> {
        OpenSSL::Z operator () (const number::Z_bytes<r, neg, word> &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct convert<OpenSSL::Z, number::bounded<is_signed, r, size, word>> {
        OpenSSL::Z operator () (const number::bounded<is_signed, r, size, word> &) const;
    };

    template <bool is_signed, endian r, size_type size, Word word>
    struct convert<number::bounded<is_signed, r, size, word>, OpenSSL::Z> {
        number::bounded<is_signed, r, size, word> operator () (const OpenSSL::Z &) const;
    };

    template <negativity neg, hex_case zz> struct convert<OpenSSL::Z, hex::integer<neg, zz>> {
        OpenSSL::Z operator () (const hex::integer<neg, zz> &) const;
    };

    template <> struct convert<CryptoPP::Z, dec_uint> {
        CryptoPP::Z operator () (const dec_uint &) const;
    };

    template <> struct convert<OpenSSL::Z, dec_uint> {
        OpenSSL::Z operator () (const dec_uint &) const;
    };

    template <> struct convert<CryptoPP::Z, dec_int> {
        CryptoPP::Z operator () (const dec_int &) const;
    };

    template <> struct convert<OpenSSL::Z, dec_int> {
        OpenSSL::Z operator () (const dec_int &) const;
    };

    template <> struct convert<dec_int, CryptoPP::Z> {
        dec_int operator () (const CryptoPP::Z &) const;
    };

    template <> struct convert<dec_int, OpenSSL::Z> {
        dec_int operator () (const OpenSSL::Z &) const;
    };

    template <> struct convert<dec_uint, CryptoPP::Z> {
        dec_uint operator () (const CryptoPP::Z &) const;
    };

    template <> struct convert<dec_uint, OpenSSL::Z> {
        dec_uint operator () (const OpenSSL::Z &) const;
    };

    template <negativity neg, hex_case zz> struct convert<hex::integer<neg, zz>, CryptoPP::Z> {
        hex::integer<neg, zz> operator () (const CryptoPP::Z &) const;
    };

    template <negativity neg, hex_case zz> struct convert<hex::integer<neg, zz>, OpenSSL::Z> {
        hex::integer<neg, zz> operator () (const OpenSSL::Z &) const;
    };

    template <> struct times<CryptoPP::Z, CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &a, const CryptoPP::Z &b);

        nonzero<CryptoPP::Z> operator () (const nonzero<CryptoPP::Z> &a, const nonzero<CryptoPP::Z> &b);
    };

    template <> struct times<OpenSSL::Z, OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &a, const OpenSSL::Z &b);

        nonzero<OpenSSL::Z> operator () (const nonzero<OpenSSL::Z> &a, const nonzero<OpenSSL::Z> &b);
    };
}

namespace data::math::number {

    template <> struct increment<CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &);
    };

    template <> struct decrement<CryptoPP::Z> {
        CryptoPP::Z operator () (const CryptoPP::Z &);
    };

    template <> struct increment<OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &);
    };

    template <> struct decrement<OpenSSL::Z> {
        OpenSSL::Z operator () (const OpenSSL::Z &);
    };
}
#endif

// Definitions of functions that do not need to know the size of the number types.
namespace data::math::number {

    template <bool x, endian r, size_type n, bool y, endian o, size_type z, Word word>
    constexpr bool operator == (const bounded<x, r, n, word> &a, const bounded<y, o, z, word> &b) {
        return (a <=> b) == 0;
    }

    template <bool x, endian r, size_type n, bool y, endian o, size_type z, Word word>
    constexpr bool operator == (const bounded<x, r, n, word> &a, const endian_integral<y, o, z> &b) {
        return (a <=> b) == 0;
    }

    template <std::integral I, bool u, endian r, size_type size, Word word>
    constexpr bool operator == (I x, const bounded<u, r, size, word> &y) {
        return (x <=> y) == 0;
    }

    template <bool u, endian r, size_type size, Word word, std::integral I>
    constexpr bool operator == (const bounded<u, r, size, word> &x, I y) {
        return (x <=> y) == 0;
    }

    template <endian r, size_type size, endian o, Word word>
    bool inline operator == (const bound<r, size, word> &a, const Z_bytes<o, negativity::twos, word> &b) {
        return (a <=> b) == 0;
    }

    template <endian r, size_type size, endian o, Word word>
    bool inline operator == (const ubound<r, size, word> &a, const N_bytes<o, word> &b) {
        return (a <=> b) == 0;
    }

    template <endian r, negativity c, Word word>
    bool inline operator == (const Z_bytes<r, c, word> &a, const Z_bytes<r, c, word> &b) {
        return (a <=> b) == 0;
    }

    template <bool is_signed, endian r, size_type size, Word word>
    bool inline operator == (const Z &a, const bounded<is_signed, r, size, word> &b) {
        return (a <=> b) == 0;
    }

    template <bool is_signed, endian r, size_type size, Word word>
    bool inline operator == (const N &a, const bounded<is_signed, r, size, word> &b) {
        return (a <=> b) == 0;
    }

    template <endian r, negativity neg, Word word>
    bool inline operator == (const Z &a, const Z_bytes<r, neg, word> &b) {
        return (a <=> b) == 0;
    }

    template <endian r, Word word>
    bool inline operator == (const N &a, const N_bytes<r, word> &b) {
        return (a <=> b) == 0;
    }
}

#if DATA_CRYPTO
namespace CryptoPP {
    bool inline operator == (const Z &a, const Z &b) {
        return (a <=> b) == 0;
    }

    bool inline operator == (const Z &a, const data::Z &b) {
        return (a <=> b) == 0;
    }
}

namespace OpenSSL {
    bool inline operator == (const Z &a, const Z &b) {
        return (a <=> b) == 0;
    }

    bool inline operator == (const Z &a, const data::Z &b) {
        return (a <=> b) == 0;
    }
}
#endif

