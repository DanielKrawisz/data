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
        static Z_bytes zero (size_t size = 0);

        Z_bytes () : oriented<r, word> {} {}

        // implicitly convert from fixed size types.
        // this is important so that we can write literals
        // that will be automatically converted. We throw
        // if we try to construct with a negative number.
        template <std::integral I> Z_bytes (I x);

        template <endian Order, std::integral T, std::size_t n_bits, alignment Align>
        Z_bytes (const endian_arithmetic<Order, T, n_bits, Align> &x);

        template <bool is_signed, endian o, size_t size, Word w>
        Z_bytes (const bounded<is_signed, o, size, w> &n);

        // Implicitly convert from unsigned N_bytes number types.
        template <data::endian o, Word w> requires Unsame<N_bytes<o, w>, Z_bytes>
        Z_bytes (const N_bytes<o, w> &n);

        // explicitly convert from signed Z_bytes types.

        template <endian o, negativity neg, Word w> requires (neg != negativity::nones)
        explicit Z_bytes (const Z_bytes<o, neg, w> &n);

        explicit Z_bytes (string_view x): Z_bytes {read (x)} {}
        explicit Z_bytes (slice<const word> x): Z_bytes {read (x)} {}

        template <hex_case zz> explicit Z_bytes (const hex::uint<zz> &);

        explicit Z_bytes (const dec_uint &u): Z_bytes {read (u)} {}

        explicit operator double () const;

        template <std::integral I> explicit operator I () const;

        explicit Z_bytes (bytestring<word> &&b): oriented<r, word> {std::move (b)} {}

        explicit operator bool () const;

    };

    template <endian r, Word word>
    struct Z_bytes<r, negativity::twos, word> : oriented<r, word> {

        Z_bytes (const Z_bytes &) = default;
        Z_bytes (Z_bytes &&) = default;
        Z_bytes &operator = (const Z_bytes &) = default;
        Z_bytes &operator = (Z_bytes &&) = default;

        Z_bytes () : oriented<r, word> {} {}

        // construct from any number literal.
        template <std::integral I> Z_bytes (I x);

        template <data::endian Order, std::integral T, std::size_t n_bits, alignment Align>
        Z_bytes (const endian_arithmetic<Order, T, n_bits, Align> &x);

        template <bool is_signed, data::endian o, size_t size, Word w>
        Z_bytes (const bounded<is_signed, o, size, w> &n);

        Z_bytes (const N_bytes<r, word> &n);

        // string constructors.
        static Z_bytes read (string_view x);

        static Z_bytes read (slice<const word> x);

        explicit Z_bytes (string_view x) : Z_bytes {read (x)} {}

        explicit Z_bytes (slice<const word> x): Z_bytes {read (x)} {}

        template <hex_case zz> explicit Z_bytes (const hex::int2<zz> &);

        explicit Z_bytes (const dec_uint &u): Z_bytes {read (u)} {}

        explicit Z_bytes (const dec_int &u): Z_bytes {read (u)} {}

        // TODO get rid of this and replace with a constructor.
        operator Z_bytes<r, negativity::BC, word> () const;

        explicit operator double () const;

        static Z_bytes zero (size_t size = 0);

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

        // string constructors.
        static Z_bytes read (string_view x);
        static Z_bytes read (slice<const word> x);
        explicit Z_bytes (string_view x): Z_bytes {read (x)} {}
        explicit Z_bytes (slice<const word> x): Z_bytes {read (x)} {}

        template <hex_case zz> explicit Z_bytes (const hex::intBC<zz> &);
        explicit Z_bytes (const dec_uint &u): Z_bytes {read (u)} {}
        explicit Z_bytes (const dec_int &u): Z_bytes {read (u)} {}

        // we need this constructor because the compiler gets confused
        // with the bool constructor when we try to use string literals.
        Z_bytes (const char *x): Z_bytes {string_view {x, std::strlen (x)}} {}

        explicit operator double () const;

        static Z_bytes zero (size_t size = 0, bool negative = false);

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

}
