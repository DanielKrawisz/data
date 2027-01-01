// Copyright (c) 2019-2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/bytes.hpp>
#include <data/float.hpp>
#include <data/math/number/numbers.hpp>
#include <data/arithmetic/complementary.hpp>

#include <data/exception.hpp>

namespace data {

    namespace math::number {

        template <endian r, size_type size, Word word> struct bounded_base : public oriented<r, word, size> {
            constexpr bounded_base () : oriented<r, word, size> () {}

            constexpr bounded_base (slice<const word> v): oriented<r, word, size> (v) {}
        };

        template <endian r, size_type size> struct bounded_base<r, size, byte> : public oriented<r, byte, size> {
            constexpr bounded_base () : oriented<r, byte, size> () {}

            constexpr bounded_base (slice<const byte> v): oriented<r, byte, size> (v) {}

            // array-style constructor
            constexpr bounded_base (std::initializer_list<byte> x): oriented<r, byte, size> {x} {}
        };

        template <endian r, size_type size, Word word>
        struct bounded<false, r, size, word> : public bounded_base<r, size, word> {
            using bounded_base<r, size, word>::bounded_base;

            // Implicitly convert from a smaller or equal size number of any sign.
            // This means that we may convert negative numbers to positive.
            // Bizarre, but this is how c++ works.

            template <std::integral I> requires (sizeof (I) <= (size * sizeof (word)))
            constexpr bounded (I x);

            template <bool x, endian o, size_type u, Word w>
            requires (u * sizeof (w) <= (size * sizeof (word)))
            constexpr bounded (const bounded<x, o, u, w> &n);

            template <data::endian Order, class T, size_type n_bits, alignment Align>
            requires (n_bits / CHAR_BIT <= (size * sizeof (word)))
            constexpr bounded (const endian_arithmetic<Order, T, n_bits, Align> &x);

            template <std::integral I> requires ((size * sizeof (word)) <= sizeof (I))
            constexpr operator I () const;

            template <data::endian Order, class T, size_type n_bits, alignment Align>
            requires ((size * sizeof (word)) <= n_bits / CHAR_BIT)
            constexpr operator endian_arithmetic<Order, T, n_bits, Align> () const;

            // explicitly convert from a larger number.

            template <bool x, endian o, size_type u, Word w>
            requires (u * sizeof (w) > (size * sizeof (word)))
            constexpr explicit bounded (const bounded<x, o, u, w> &n);

            template <data::endian Order, class T, size_type n_bits, alignment Align>
            requires (n_bits / CHAR_BIT > (size * sizeof (word)))
            constexpr explicit bounded (const endian_arithmetic<Order, T, n_bits, Align> &x);

            template <std::integral I> requires (sizeof (I) > (size * sizeof (word)))
            constexpr explicit bounded (I x);

            // throw if out of bounds.
            template <endian o, negativity neg, Word w>
            explicit bounded (const Z_bytes<o, neg, w> &z);

            template <std::integral I> requires ((size * sizeof (word)) > sizeof (I))
            constexpr explicit operator I () const;

            template <data::endian Order, class T, size_type n_bits, alignment Align>
            requires ((size * sizeof (word)) > n_bits / CHAR_BIT)
            constexpr explicit operator endian_arithmetic<Order, T, n_bits, Align> () const;

            // convert to double
            constexpr explicit operator double () const;

            // The string can be a hex string or a representation of a number.
            // explicit bounded (const data::string &s): bounded (read (s)} {}
            constexpr explicit bounded (const char *x): bounded (string_view {x, std::strlen (x)}) {}
            constexpr explicit bounded (const string_view);
            constexpr static bounded read (string_view x) {
                return bounded (x);
            }

            // TODO we shouldn't need this.
            division<bounded> divmod (const bounded &) const;

            constexpr static bounded max ();
            constexpr static bounded min ();

            // TODO do we need this?
            static N_bytes<r, word> modulus ();

            explicit operator bool () const {
                return !is_zero (*this);
            }

        };

        template <endian r, size_type size, Word word>
        struct bounded<true, r, size, word> : public bounded_base<r, size, word> {
            using bounded_base<r, size, word>::bounded_base;

            // implicitly convert from a smaller or equal size signed number.

            template <bool is_signed, endian o, size_type u, Word w>
            requires (u * sizeof (w) < (size * sizeof (word)) || u * sizeof (w) == (size * sizeof (word)) && is_signed)
            constexpr bounded (const bounded<is_signed, o, u, w> &n);

            template <endian o, class T, size_type n_bits>
            requires (n_bits / CHAR_BIT < (size * sizeof (word)) || n_bits / CHAR_BIT == (size * sizeof (word)) && std::signed_integral<T>)
            constexpr bounded (const endian_arithmetic<o, T, n_bits, alignment::no> &n);

            template <std::integral I>
            requires (sizeof (I) < (size * sizeof (word)) || sizeof (I) == (size * sizeof (word)) && std::signed_integral<I>)
            constexpr bounded (I x);

            // Explicitly convert from a greater size or equal size unsigned number.

            template <bool is_signed, endian o, size_type u, Word w>
            requires (u * sizeof (w) > (size * sizeof (word)) || u * sizeof (w) == (size * sizeof (word)) && !is_signed)
            constexpr explicit bounded (const bounded<is_signed, o, u, w> &n);

            template <endian o, class T, size_type n_bits>
            requires (n_bits / CHAR_BIT > (size * sizeof (word)) || n_bits / CHAR_BIT == (size * sizeof (word)) && std::unsigned_integral<T>)
            constexpr explicit bounded (const endian_arithmetic<o, T, n_bits, alignment::no> &n);

            template <std::integral I>
            requires (sizeof (I) > (size * sizeof (word)) || sizeof (I) == (size * sizeof (word)) && std::unsigned_integral<I>)
            constexpr explicit bounded (I x);

            template <endian o, negativity neg, Word w>
            explicit bounded (const Z_bytes<o, neg, w> &z);

            constexpr explicit bounded (const char *x): bounded (string_view {x, std::strlen (x)}) {}
            explicit bounded (const std::string &s): bounded (read (s)) {}
            constexpr explicit bounded (string_view s);

            constexpr static bounded read (string_view x);

            division<bounded> divmod (const bounded &) const;

            explicit bounded (slice<word, size>);

            constexpr explicit operator double () const;

            template <std::integral I> constexpr explicit operator I () const;

            constexpr static bounded max ();
            constexpr static bounded min ();

            explicit operator bool () const {
                return !is_zero (*this);
            }

        };
    }

    namespace math {

        template <bool is_signed, endian r, size_type size, Word word>
        struct numeric_limits<number::bounded<is_signed, r, size, word>> {
            constexpr static const number::bounded<is_signed, r, size, word> Max = number::bounded<is_signed, r, size, word>::max ();
            constexpr static const number::bounded<is_signed, r, size, word> Min = number::bounded<is_signed, r, size, word>::min ();

            constexpr static const number::bounded<is_signed, r, size, word> &max () {
                return Max;
            }

            constexpr static const number::bounded<is_signed, r, size, word> &min () {
                return Min;
            }
        };

    }

}
