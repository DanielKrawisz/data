// Copyright (c) 2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/integral.hpp>

namespace data::crypto::SEC {

    template <size_type Size> struct point;

    template <size_type Size> writer<byte> &operator << (writer<byte> &, const point<Size> &);
    template <size_type Size> reader<byte> &operator >> (reader<byte> &, point<Size> &);

    enum class sign : byte {
        infinite = 0x00,
        even = 0x02,
        odd = 0x03,
    };

    enum class prefix : byte {
        infinite = 0x00,
        compressed_even = 0x02,
        compressed_odd = 0x03,
        uncompressed = 0x04
    };

    writer<byte> &operator << (writer<byte> &, const prefix &);
    reader<byte> &operator >> (reader<byte> &, prefix &);

    template <size_type Size> struct point : bytes {
        using bytes::bytes;

        // There are two representations of public
        // keys that are allowed in Bitcoin.
        // compressed is default.
        constexpr static size_type CompressedSize {Size + 1};
        constexpr static size_type UncompressedSize {Size * 2 + 1};

        point ();
        point (const uint_big<Size> &, const uint_big<Size> &);
        point (const uint_big<Size> &, SEC::prefix);

        SEC::prefix prefix () const;
        SEC::sign sign () const;

        bool valid () const;

        bool infinite () const;
        bool compressed () const;
        bool uncompressed () const;

        static bool infinite (byte_slice);
        static bool compressed (byte_slice);
        static bool uncompressed (byte_slice);

        static bool valid (byte_slice);

        static SEC::prefix prefix (byte_slice);
        static SEC::sign sign (byte_slice);

    };

    template <size_type Size> inline point<Size>::point (): bytes {0x00} {}

    template <size_type Size> inline point<Size>::point (const uint_big<Size> &x, const uint_big<Size> &y): bytes {} {
        this->resize (Size * 2 + 1);
        (*this)[0] = byte (prefix::uncompressed);
        std::copy (x.begin (), x.end (), this->begin () + 1);
        std::copy (y.begin (), y.end (), this->begin () + 1 + Size);
    }

    template <size_type Size> inline point<Size>::point (const uint_big<Size> &x, SEC::prefix p): bytes {std::vector<byte> (Size + 1)} {
        (*this)[0] = byte (p);
        std::copy (x.begin (), x.end (), this->begin () + 1);
    }

    template <size_type Size> bool inline point<Size>::valid () const {
        return valid (*this);
    }

    template <size_type Size> prefix inline point<Size>::prefix () const {
        return prefix (*this);
    }

    template <size_type Size> sign inline point<Size>::sign () const {
        return sign (*this);
    }

    template <size_type Size> bool inline point<Size>::infinite () const {
        return infinite (*this);
    }

    template <size_type Size> bool inline point<Size>::compressed () const {
        return compressed (*this);
    }

    template <size_type Size> bool inline point<Size>::uncompressed () const {
        return uncompressed (*this);
    }

    template <size_type Size> bool inline point<Size>::infinite (byte_slice x) {
        return x.size () == 1 && SEC::prefix {x[0]} == SEC::prefix::infinite;
    }

    template <size_type Size> bool inline point<Size>::compressed (byte_slice x) {
        return x.size () == CompressedSize && (SEC::prefix {x[0]} == SEC::prefix::compressed_even || SEC::prefix {x[0]} == SEC::prefix::compressed_odd);
    }

    template <size_type Size> bool inline point<Size>::uncompressed (byte_slice x) {
        return x.size () == UncompressedSize && SEC::prefix {x[0]} == SEC::prefix::uncompressed;
    }

    template <size_type Size> bool inline point<Size>::valid (byte_slice x) {
        return infinite (x) || compressed (x) || uncompressed (x);
    }

    template <size_type Size> prefix inline point<Size>::prefix (byte_slice x) {
        if (!valid (x)) throw exception {} << "invalid pubkey";
        return SEC::prefix {x[0]};
    }

    template <size_type Size> sign inline point<Size>::sign (byte_slice x) {
        if (infinite (x)) return SEC::sign::infinite;
        if (compressed (x)) return SEC::sign {x[0]};
        if (uncompressed (x)) return x[-1] & 1 ? SEC::sign::odd : SEC::sign::even;
        throw exception {} << "invalid pubkey";
    }

    writer<byte> inline &operator << (writer<byte> &w, const prefix &p) {
        return w << byte (p);
    }

    reader<byte> inline &operator >> (reader<byte> &r, prefix &p) {
        byte b;
        r >> b;
        if (b == 0x01 || b > 0x04) throw exception {} << "invalid prefix format";
        p = prefix (b);
    }

    template <size_type Size> writer<byte> inline &operator << (writer<byte> &w, const point<Size> &p) {
        return w << static_cast<const bytes &> (p);
    }

    template <size_type Size> reader<byte> &operator >> (reader<byte> &r, point<Size> &p) {
        prefix pre;
        r >> pre;

        if (pre == prefix::infinite) {
            p = point<Size> {};
            return r;
        }

        uint_big<Size> x;
        r >> x;

        if (pre == prefix::uncompressed) {
            uint_big<Size> y;
            r >> y;
            p = point<Size> {x, y};
            return r;
        }

        p = point<Size> {x, pre};

        return r;

    }

}
