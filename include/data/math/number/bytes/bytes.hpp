// Copyright (c) 2022 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/bytes.hpp>
#include <data/math/number/bounded/bounded.hpp>
#include <data/arithmetic/complementary.hpp>

#include <data/exception.hpp>

namespace data::math::number {

    // N_bytes is a representation of the natural numbers that
    // is also a string of bytes. It has an order parameter
    // representing endianness.
    template <endian r, Word word> struct Z_bytes<r, negativity::nones, word> : oriented<r, word> {
        using oriented<r, word>::oriented;

        Z_bytes (const Z_bytes &) = default;
        Z_bytes (Z_bytes &&) = default;
        Z_bytes &operator = (const Z_bytes &) = default;
        Z_bytes &operator = (Z_bytes &&) = default;

        // read in a standard number representation as a string.
        // decimal and hexidecimal are both accepted. In hexidecimal,
        // the number will be read to be identical with the hexidecimal
        // representation, including extra leading zeros.
        // for example, "0x00" and "0x" are both representations of zero
        // but different strings of bytes.
        static Z_bytes read (string_view x);

        // read in the number as a string of bytes.
        static Z_bytes read (slice<const word> x);

        // trim the number to its minimal representation.
        Z_bytes &trim ();

        // get a representation of zero of any size.
        static Z_bytes zero (size_type size = 0);

        Z_bytes () : oriented<r, word> {} {}

        // implicitly convert from fixed size types.
        // this is important so that we can write literals
        // that will be automatically converted. We throw
        // if we try to construct with a negative number.
        template <std::integral I> Z_bytes (I x);

        template <endian Order, std::integral T, size_type n_bits, alignment Align>
        Z_bytes (const endian_arithmetic<Order, T, n_bits, Align> &x);

        template <bool is_signed, endian o, size_type size, Word w>
        Z_bytes (const bounded<is_signed, o, size, w> &n);

        // Implicitly convert from unsigned N_bytes number types.
        template <data::endian o, Word w> requires Unsame<N_bytes<o, w>, Z_bytes>
        Z_bytes (const N_bytes<o, w> &n);

        // explicitly construct from signed Z_bytes types.
        template <endian o, negativity neg, Word w> requires (neg != negativity::nones)
        explicit Z_bytes (const Z_bytes<o, neg, w> &n);

        // string constructors.
        explicit Z_bytes (string_view x): Z_bytes {read (x)} {}
        explicit Z_bytes (slice<const word> x): Z_bytes {read (x)} {}

        Z_bytes (const char *x): Z_bytes {string_view {x, std::strlen (x)}} {}

        template <hex_case zz> explicit Z_bytes (const hex::uint<zz> &);

        explicit Z_bytes (const dec_uint &u): Z_bytes {read (u)} {}

        explicit operator double () const;

        template <std::integral I> explicit operator I () const;

        explicit Z_bytes (bytestring<word> &&b): oriented<r, word> {std::move (b)} {}

        explicit operator bool () const;

    };

    template <endian r, Word word>
    struct Z_bytes<r, negativity::twos, word> : oriented<r, word> {
        using oriented<r, word>::oriented;

        Z_bytes (const Z_bytes &) = default;
        Z_bytes (Z_bytes &&) = default;
        Z_bytes &operator = (const Z_bytes &) = default;
        Z_bytes &operator = (Z_bytes &&) = default;

        Z_bytes () : oriented<r, word> {} {}

        // construct from any number literal.
        template <std::integral I> Z_bytes (I x);

        template <data::endian Order, std::integral T, size_type n_bits, alignment Align>
        Z_bytes (const endian_arithmetic<Order, T, n_bits, Align> &x);

        template <bool is_signed, data::endian o, size_type size, Word w>
        Z_bytes (const bounded<is_signed, o, size, w> &n);

        Z_bytes (const N_bytes<r, word> &n);

        // string constructors.
        static Z_bytes read (string_view x);

        static Z_bytes read (slice<const word> x);

        explicit Z_bytes (string_view x) : Z_bytes {read (x)} {}

        explicit Z_bytes (slice<const word> x): Z_bytes {read (x)} {}

        Z_bytes (const char *x): Z_bytes {string_view {x, std::strlen (x)}} {}

        template <hex_case zz> explicit Z_bytes (const hex::int2<zz> &);

        explicit Z_bytes (const dec_uint &u): Z_bytes {read (u)} {}

        explicit Z_bytes (const dec_int &u): Z_bytes {read (u)} {}

        // TODO get rid of this and replace with a constructor.
        operator Z_bytes<r, negativity::BC, word> () const;

        explicit operator double () const;

        static Z_bytes zero (size_type size = 0);

        // cast to any built in type
        template <std::integral I>
        explicit operator I () const;

        Z_bytes &trim ();

        explicit Z_bytes (bytestring<word> &&b) : oriented<r, word> {std::move (b)} {}

        explicit Z_bytes (const hex_string &x): oriented<r, word> {x} {}

        explicit operator bool () const;

    };

    // for little endian, these are an implementation of bitcoin numbers.
    template <endian r, Word word>
    struct Z_bytes<r, negativity::BC, word> : oriented<r, word> {
        using oriented<r, word>::oriented;

        Z_bytes (const Z_bytes &) = default;
        Z_bytes (Z_bytes &&) = default;
        Z_bytes &operator = (const Z_bytes &) = default;
        Z_bytes &operator = (Z_bytes &&) = default;

        //explicit Z_bytes (const std::string &);
        Z_bytes () : oriented<r, word> {} {}

        Z_bytes (bool);

        // construct from any number literal.
        template <std::integral I> Z_bytes (I x);

        Z_bytes (const N_bytes<r, word> &n);

        // explicitly convert from bounded types.
        template <bool x, endian o, size_type u, Word w>
        explicit Z_bytes (const bounded<x, o, u, w> &n);

        // string constructors.
        static Z_bytes read (string_view x);
        static Z_bytes read (slice<const word> x);
        explicit Z_bytes (string_view x): Z_bytes {read (x)} {}
        explicit Z_bytes (slice<const word> x): Z_bytes {read (x)} {}

        template <hex_case zz> explicit Z_bytes (const hex::intBC<zz> &);
        explicit Z_bytes (const dec_uint &u): Z_bytes {read (u)} {}
        explicit Z_bytes (const dec_int &u): Z_bytes {read (u)} {}

        Z_bytes (const char *x): Z_bytes {string_view {x, std::strlen (x)}} {}

        explicit operator double () const;

        static Z_bytes zero (size_type size = 0, bool negative = false);

        // cast to any built-in type.
        template <std::integral I>
        explicit operator I () const;

        explicit operator bool () const {
            return !data::is_zero (*this);
        }

        // TODO get rid of these and replace with a constructor.
        operator Z_bytes<encoding::endian::opposite (r), negativity::BC, word> () const;
        operator Z_bytes<r, negativity::twos, word> () const;

        Z_bytes &trim ();

        Z_bytes (bytestring<word> &&b): oriented<r, word> {std::move (b)} {}
    };

    // increment and decrement
    template <endian r, Word word>
    nonzero<N_bytes<r, word>> inline increment<N_bytes<r, word>>::operator () (const N_bytes<r, word> &n) {
        nonzero<N_bytes<r, word>> v {n};
        ++v.Value;
        return v;
    }

    template <endian r, Word word>
    N_bytes<r, word> inline decrement<N_bytes<r, word>>::operator () (const nonzero<N_bytes<r, word>> &n) {
        auto x = n.Value;
        return --x;
    }

    template <endian r, Word word>
    N_bytes<r, word> inline decrement<N_bytes<r, word>>::operator () (const N_bytes<r, word> &n) {
        if (data::is_zero (n)) return n;
        auto x = n;
        return --x;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline increment<Z_bytes<r, c, word>>::operator () (const Z_bytes<r, c, word> &n) {
        auto x = n;
        return ++x;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline decrement<Z_bytes<r, c, word>>::operator () (const Z_bytes<r, c, word> &n) {
        auto x = n;
        return --x;
    }

    // some functions that can easily be implemented as other functions using conversions.

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator ~ (const N_bytes<r, word> &b) {
        return ~Z_bytes<r, negativity::twos, word> (b);
    }

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator ^ (
        const Z_bytes<r, negativity::twos, word> &a, const N_bytes<r, word> &b) {
        return a ^ Z_bytes<r, negativity::twos, word> (b);
    }

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator ^ (
        const N_bytes<r, word> &a, const Z_bytes<r, negativity::twos, word> &b) {
        return Z_bytes<r, negativity::twos, word> (a) ^ b;
    }

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator & (
        const Z_bytes<r, negativity::twos, word> &a, const N_bytes<r, word> &b) {
        return a & Z_bytes<r, negativity::twos, word> (b);
    }

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator & (
        const N_bytes<r, word> &a, const Z_bytes<r, negativity::twos, word> &b) {
        return Z_bytes<r, negativity::twos, word> (a) & b;
    }

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator | (
        const Z_bytes<r, negativity::twos, word> &a, const N_bytes<r, word> &b) {
        return a | Z_bytes<r, negativity::twos, word> (b);
    }

    template <endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator | (
        const N_bytes<r, word> &a, const Z_bytes<r, negativity::twos, word> &b) {
        return Z_bytes<r, negativity::twos, word> (a) | b;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator + (const Z_bytes<r, c, word> &a, const N_bytes<r, word> &b) {
        return a + Z_bytes<r, c, word> (b);
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator - (const Z_bytes<r, c, word> &a, const N_bytes<r, word> &b) {
        return a - Z_bytes<r, c, word> (b);
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator - (const Z_bytes<r, c, word> &a, const Z_bytes<r, c, word> &b) {
        return a + (-b);
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator * (const Z_bytes<r, c, word> &a, const N_bytes<r, word> &b) {
        return a * Z_bytes<r, c, word> (b);
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator + (const N_bytes<r, word> &a, const Z_bytes<r, c, word> &b) {
        return Z_bytes<r, c, word> (a) + b;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator - (const N_bytes<r, word> &a, const Z_bytes<r, c, word> &b) {
        return Z_bytes<r, c, word> (a) - b;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator * (const N_bytes<r, word> &a, const Z_bytes<r, c, word> &b) {
        return Z_bytes<r, c, word> (a) * b;
    }

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> inline operator + (const N_bytes<r, word> &u, I x) {
        return u + N_bytes<r, word> (x);
    }

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> inline operator - (const N_bytes<r, word> &u, I x) {
        return u - N_bytes<r, word> (x);
    }

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> inline operator * (const N_bytes<r, word> &u, I x) {
        return u * N_bytes<r, word> (x);
    }

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> inline operator + (I x, const N_bytes<r, word> &u) {
        return u + N_bytes<r, word> (x);
    }

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> inline operator - (I x, const N_bytes<r, word> &u) {
        return N_bytes<r, word> (x) - u;
    }

    template <std::unsigned_integral I, endian r, Word word>
    N_bytes<r, word> inline operator * (I x, const N_bytes<r, word> &u) {
        return u * N_bytes<r, word> (x);
    }

    template <endian r, negativity neg, Word word, std::integral I>
    Z_bytes<r, neg, word> inline operator + (const Z_bytes<r, neg, word> &z, I x) {
        return z + Z_bytes<r, neg, word> (x);
    }

    template <endian r, negativity neg, Word word, std::integral I>
    Z_bytes<r, neg, word> inline operator - (const Z_bytes<r, neg, word> &z, I x) {
        return z - Z_bytes<r, neg, word> (x);
    }

    template <endian r, negativity neg, Word word, std::integral I>
    Z_bytes<r, neg, word> inline operator * (const Z_bytes<r, neg, word> &z, I x) {
        return z * Z_bytes<r, neg, word> (x);
    }

    template <std::integral I, endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> inline operator + (I x, const Z_bytes<r, neg, word> &z) {
        return Z_bytes<r, neg, word> (x) + z;
    }

    template <std::integral I, endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> inline operator - (I x, const Z_bytes<r, neg, word> &z) {
        return Z_bytes<r, neg, word> (x) - z;
    }

    template <std::integral I, endian r, negativity neg, Word word>
    Z_bytes<r, neg, word> inline operator * (I x, const Z_bytes<r, neg, word> &z) {
        return Z_bytes<r, neg, word> (x) * z;
    }

    template <endian r, Word word, std::signed_integral I>
    Z_bytes<r, negativity::twos, word> inline operator + (const N_bytes<r, word> &u, I x) {
        return Z_bytes<r, negativity::twos, word> (u) + Z_bytes<r, negativity::twos, word> (x);
    }

    template <endian r, Word word, std::signed_integral I>
    Z_bytes<r, negativity::twos, word> inline operator - (const N_bytes<r, word> &u, I x) {
        return Z_bytes<r, negativity::twos, word> (u) - Z_bytes<r, negativity::twos, word> (x);
    }

    template <endian r, Word word, std::signed_integral I>
    Z_bytes<r, negativity::twos, word> inline operator * (const N_bytes<r, word> &u, I x) {
        return Z_bytes<r, negativity::twos, word> (u) * Z_bytes<r, negativity::twos, word> (x);
    }

    template <std::signed_integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator + (I x, const N_bytes<r, word> &u) {
        return Z_bytes<r, negativity::twos, word> (x) + Z_bytes<r, negativity::twos, word> (u);
    }

    template <std::signed_integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator - (I x, const N_bytes<r, word> &u) {
        return Z_bytes<r, negativity::twos, word> (x) - Z_bytes<r, negativity::twos, word> (u);
    }

    template <std::signed_integral I, endian r, Word word>
    Z_bytes<r, negativity::twos, word> inline operator * (I x, const N_bytes<r, word> &u) {
        return Z_bytes<r, negativity::twos, word> (x) * Z_bytes<r, negativity::twos, word> (u);
    }

    template <endian r, Word word>
    N_bytes<r, word> inline &operator += (N_bytes<r, word> &x, const N_bytes<r, word> &n) {
        return x = x + n;
    }

    template <endian r, Word word>
    N_bytes<r, word> inline &operator -= (N_bytes<r, word> &x, const N_bytes<r, word> &n) {
        return x = x - n;
    }

    template <endian r, Word word>
    N_bytes<r, word> inline &operator *= (N_bytes<r, word> &x, const N_bytes<r, word> &n) {
        return x = x * n;
    }

    template <endian r, Word word>
    N_bytes<r, word> inline &operator <<= (N_bytes<r, word> &x, int64 i) {
        return x = x << i;
    }

    template <endian r, Word word>
    N_bytes<r, word> inline &operator >>= (N_bytes<r, word> &x, int64 i) {
        return x = x >> i;
    }

    // post increment
    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator ++ (Z_bytes<r, c, word> &x, int) {
        Z_bytes<r, c, word> z = x;
        ++x;
        return z;
    }

    // post increment
    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline operator -- (Z_bytes<r, c, word> &x, int) {
        Z_bytes<r, c, word> z = x;
        --x;
        return z;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline &operator += (Z_bytes<r, c, word> &x, const Z_bytes<r, c, word> &n) {
        return x = x + n;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline &operator -= (Z_bytes<r, c, word> &x, const Z_bytes<r, c, word> &n) {
        return x = x - n;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline &operator *= (Z_bytes<r, c, word> &x, const Z_bytes<r, c, word> &n) {
        return x = x * n;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline &operator /= (Z_bytes<r, c, word> &a, const Z_bytes<r, c, word> &b) {
        return a = a / b;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline &operator <<= (Z_bytes<r, c, word> &x, int64 i) {
        return x = x << i;
    }

    template <endian r, negativity c, Word word>
    Z_bytes<r, c, word> inline &operator >>= (Z_bytes<r, c, word> &x, int64 i) {
        return x = x >> i;
    }

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> inline &operator += (N_bytes<r, word> &x, I n) {
        return x = x + n;
    }

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> inline &operator -= (N_bytes<r, word> &x, I n) {
        return x = x - n;
    }

    template <endian r, Word word, std::unsigned_integral I>
    N_bytes<r, word> inline &operator *= (N_bytes<r, word> &x, I n) {
        return x = x * n;
    }

    template <endian r, Word word, std::integral I>
    math::Z_bytes<r, word> inline &operator += (math::Z_bytes<r, word> &x, I n) {
        return x = x + n;
    }

    template <endian r, Word word, std::integral I>
    math::Z_bytes<r, word> inline &operator -= (math::Z_bytes<r, word> &x, I n) {
        return x = x - n;
    }

    template <endian r, Word word, std::integral I>
    math::Z_bytes<r, word> inline &operator *= (math::Z_bytes<r, word> &x, I n) {
        return x = x * n;
    }

    template <endian r, Word word, std::integral I>
    Z_bytes_BC<r, word> inline &operator += (Z_bytes_BC<r, word> &x, I n) {
        return x = x + n;
    }

    template <endian r, Word word, std::integral I>
    Z_bytes_BC<r, word> inline &operator -= (Z_bytes_BC<r, word> &x, I n) {
        return x = x - n;
    }

    template <endian r, Word word, std::integral I>
    Z_bytes_BC<r, word> inline &operator *= (Z_bytes_BC<r, word> &x, I n) {
        return x = x * n;
    }

}
