// Copyright (c) 2022 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/math/numbers.hpp>

#include <data/math/number/NTL/prime.hpp>
#include <data/math/number/NTL/random.hpp>

#if DATA_CRYPTO
#include <data/math/number/OpenSSL/random.hpp>
#include <data/math/number/CryptoPP/prime.hpp>
#include <data/math/number/CryptoPP/random.hpp>
#endif

namespace data {
    // we use a wrapper around NTL for natural numbers and integers.
    // naturals are N, integers are Z.

    using Z = math::number::Z;
    using N = math::number::N;
    
    // N_bytes and Z_bytes are big numbers with a specific
    // representation. They can be big or little endian. 
    // Z_bytes are two's complement.

    using N_bytes_little = math::N_bytes<endian::little, byte>;
    
    using N_bytes_big = math::N_bytes<endian::big, byte>;
    
    using Z_bytes_little = math::Z_bytes<endian::little, byte>;
    
    using Z_bytes_big = math::Z_bytes<endian::big, byte>;
    
    using Z_bytes_BC_little = math::Z_bytes_BC<endian::little, byte>;
    
    using Z_bytes_BC_big = math::Z_bytes_BC<endian::big, byte>;
    
    // string numbers. 
    using dec_uint = encoding::decimal::string;
    using dec_int = encoding::signed_decimal::string;
    using hex_uint = hex::uint<hex_case::lower>;
    using hex_int = hex::int2<hex_case::lower>;
    using hex_int_BC = hex::intBC<hex_case::lower>;
    using base58_uint = encoding::base58::string;

    static_assert (Integer<long int>);

    static_assert (Natural<N>);
    static_assert (Integer<Z>);
    static_assert (NumberSystem<Z, N>);

    static_assert (Natural<N_bytes_little>);
    static_assert (Natural<N_bytes_big>);

    static_assert (NumberSystem<Z_bytes_little, N_bytes_little>);
    static_assert (NumberSystem<Z_bytes_big, N_bytes_big>);

    static_assert (Integer<Z_bytes_BC_little>);
    static_assert (Integer<Z_bytes_BC_big>);
    static_assert (NumberSystem<Z_bytes_BC_little>);
    static_assert (NumberSystem<Z_bytes_BC_big>);

    static_assert (Natural<dec_uint>);
    static_assert (NumberSystem<dec_int, dec_uint>);

    static_assert (Natural<hex_uint>);
    static_assert (NumberSystem<hex_int, hex_uint>);

    static_assert (Integer<hex_int_BC>);
    static_assert (NumberSystem<hex_int_BC>);

    static_assert (Natural<base58_uint>);

#if DATA_CRYPTO
    static_assert (Number<CryptoPP::Z>);
    static_assert (Number<OpenSSL::Z>);
#endif
}

namespace data::math::number {
    
    // explicit instantiations
    template struct Z_bytes<endian::big, negativity::nones, byte>;
    template struct Z_bytes<endian::little, negativity::nones, byte>;
    template struct Z_bytes<endian::big, negativity::twos, byte>;
    template struct Z_bytes<endian::little, negativity::twos, byte>;
    template struct Z_bytes<endian::big, negativity::BC, byte>;
    template struct Z_bytes<endian::little, negativity::BC, byte>;
    
    template std::weak_ordering operator <=> (const Z_bytes<endian::big, negativity::nones, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    template std::weak_ordering operator <=> (const Z_bytes<endian::little, negativity::nones, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    
    template std::weak_ordering operator <=>
        (const Z_bytes<endian::big, negativity::twos, byte> &, const Z_bytes<endian::big, negativity::twos, byte> &);
    template std::weak_ordering operator <=>
        (const Z_bytes<endian::little, negativity::twos, byte> &, const Z_bytes<endian::little, negativity::twos, byte> &);
    template std::weak_ordering operator <=>
        (const Z_bytes<endian::big, negativity::BC, byte> &, const Z_bytes<endian::big, negativity::BC, byte> &);
    template std::weak_ordering operator <=>
        (const Z_bytes<endian::little, negativity::BC, byte> &, const Z_bytes<endian::little, negativity::BC, byte> &);
    
    template std::weak_ordering operator <=> (const Z_bytes<endian::big, negativity::twos, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    template std::weak_ordering operator <=> (const Z_bytes<endian::big, negativity::BC, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    template std::weak_ordering operator <=> (const Z_bytes<endian::little, negativity::twos, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    template std::weak_ordering operator <=> (const Z_bytes<endian::little, negativity::BC, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    
    template std::weak_ordering operator <=> (const Z_bytes<endian::big, negativity::twos, byte> &, int64);
    template std::weak_ordering operator <=> (const Z_bytes<endian::big, negativity::BC, byte> &, int64);
    template std::weak_ordering operator <=> (const Z_bytes<endian::little, negativity::twos, byte> &, int64);
    template std::weak_ordering operator <=> (const Z_bytes<endian::little, negativity::BC, byte> &, int64);
    
    template bool operator == (const Z_bytes<endian::big, negativity::nones, byte> &, uint64);
    template bool operator == (const Z_bytes<endian::big, negativity::twos, byte> &, int64);
    template bool operator == (const Z_bytes<endian::big, negativity::BC, byte> &, int64);
    
    template bool operator == (const Z_bytes<endian::little, negativity::nones, byte> &, uint64);
    template bool operator == (const Z_bytes<endian::little, negativity::twos, byte> &, int64);
    template bool operator == (const Z_bytes<endian::little, negativity::BC, byte> &, int64);
    
    template Z_bytes<endian::big, negativity::twos, byte> operator ~ (const Z_bytes<endian::big, negativity::nones, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator ~ (const Z_bytes<endian::big, negativity::twos, byte> &);

    template Z_bytes<endian::big, negativity::nones, byte> operator ^ (const Z_bytes<endian::big, negativity::nones, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator ^
        (const Z_bytes<endian::big, negativity::twos, byte> &, const Z_bytes<endian::big, negativity::twos, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator ^
        (const Z_bytes<endian::big, negativity::twos, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator ^
        (const Z_bytes<endian::big, negativity::nones, byte> &, const Z_bytes<endian::big, negativity::twos, byte> &);
    
    template Z_bytes<endian::big, negativity::nones, byte> operator & (const Z_bytes<endian::big, negativity::nones, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    template Z_bytes<endian::big, negativity::nones, byte> operator | (const Z_bytes<endian::big, negativity::nones, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator - (const Z_bytes<endian::big, negativity::nones, byte> &);
    
    template Z_bytes<endian::big, negativity::twos, byte> operator &
        (const Z_bytes<endian::big, negativity::twos, byte> &, const Z_bytes<endian::big, negativity::twos, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator &
        (const Z_bytes<endian::big, negativity::nones, byte> &, const Z_bytes<endian::big, negativity::twos, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator &
        (const Z_bytes<endian::big, negativity::twos, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    
    template Z_bytes<endian::big, negativity::twos, byte> operator |
        (const Z_bytes<endian::big, negativity::twos, byte> &, const Z_bytes<endian::big, negativity::twos, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator |
        (const Z_bytes<endian::big, negativity::nones, byte> &, const Z_bytes<endian::big, negativity::twos, byte> &);
    template Z_bytes<endian::big, negativity::twos, byte> operator |
        (const Z_bytes<endian::big, negativity::twos, byte> &, const Z_bytes<endian::big, negativity::nones, byte> &);
    
    template Z_bytes<endian::big, negativity::twos, byte> operator - (const Z_bytes<endian::big, negativity::twos, byte> &);
    
    template Z_bytes<endian::big, negativity::BC, byte> operator - (const Z_bytes<endian::big, negativity::BC, byte> &);
    
    template Z_bytes<endian::little, negativity::twos, byte> operator ~ (const Z_bytes<endian::little, negativity::nones, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator ~ (const Z_bytes<endian::little, negativity::twos, byte> &);

    template Z_bytes<endian::little, negativity::nones, byte> operator ^
        (const Z_bytes<endian::little, negativity::nones, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator ^
        (const Z_bytes<endian::little, negativity::twos, byte> &, const Z_bytes<endian::little, negativity::twos, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator ^
        (const Z_bytes<endian::little, negativity::twos, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator ^
        (const Z_bytes<endian::little, negativity::nones, byte> &, const Z_bytes<endian::little, negativity::twos, byte> &);
    
    template Z_bytes<endian::little, negativity::nones, byte> operator & (const Z_bytes<endian::little, negativity::nones, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    template Z_bytes<endian::little, negativity::nones, byte> operator | (const Z_bytes<endian::little, negativity::nones, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator - (const Z_bytes<endian::little, negativity::nones, byte> &);
    
    template Z_bytes<endian::little, negativity::twos, byte> operator &
        (const Z_bytes<endian::little, negativity::twos, byte> &, const Z_bytes<endian::little, negativity::twos, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator &
        (const Z_bytes<endian::little, negativity::nones, byte> &, const Z_bytes<endian::little, negativity::twos, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator &
        (const Z_bytes<endian::little, negativity::twos, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    
    template Z_bytes<endian::little, negativity::twos, byte> operator |
        (const Z_bytes<endian::little, negativity::twos, byte> &, const Z_bytes<endian::little, negativity::twos, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator |
        (const Z_bytes<endian::little, negativity::nones, byte> &, const Z_bytes<endian::little, negativity::twos, byte> &);
    template Z_bytes<endian::little, negativity::twos, byte> operator |
        (const Z_bytes<endian::little, negativity::twos, byte> &, const Z_bytes<endian::little, negativity::nones, byte> &);
    
    template Z_bytes<endian::little, negativity::twos, byte> operator - (const Z_bytes<endian::little, negativity::twos, byte> &);
    
    template Z_bytes<endian::little, negativity::BC, byte> operator - (const Z_bytes<endian::little, negativity::BC, byte> &);
    
}

namespace data::encoding::hexidecimal {
    template struct integer<negativity::nones, hex_case::lower>;
    template struct integer<negativity::nones, hex_case::upper>;
    template struct integer<negativity::twos, hex_case::lower>;
    template struct integer<negativity::twos, hex_case::upper>;
    template struct integer<negativity::BC, hex_case::lower>;
    template struct integer<negativity::BC, hex_case::upper>;
}
