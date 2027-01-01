// Copyright (c) 2025 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

// numbers of either endian of any size up to 64 bits using boost.
#include <data/encoding/endian.hpp>

#include <data/encoding/integer.hpp>

// bounded size numbers of any size (bigger than 64 bit)
#include <data/math/number/bounded.hpp>
#include <data/math/number/conversions.hpp>
#include <data/math/mod.hpp>

#include <data/exception.hpp>

namespace data {

    template <size_type size>
    consteval auto uint_word ()
    {
        static_assert (size > 0);

        if constexpr (size % sizeof (uint64_t) == 0)
            return uint64_t {};
        else if constexpr (size % sizeof (uint32_t) == 0)
            return uint32_t {};
        else if constexpr (size % sizeof (uint16_t) == 0)
            return uint16_t {};
        else if constexpr (size % sizeof (uint8_t) == 0)
            return uint8_t {};
        else
            static_assert (size == 0, "Unsupported integer size.");
    }

    template <size_type size>
    using uint = std::conditional_t<
        size / sizeof (decltype (uint_word<size> ())) == 1,
        decltype (uint_word<size> ()),
        math::ubound<
            endian::little,
            size / sizeof (decltype (uint_word<size> ())),
            decltype (uint_word<size> ())>>;

    // fixed size numbers of any size, similar to the
    // built-in types.
    template <size_type size, Word word = byte>
    using int_little = math::bound_little<size, word>;

    template <size_type size, Word word = byte>
    using int_big = math::bound_big<size, word>;

    template <size_type size, Word word = byte>
    using uint_little = math::ubound_little<size, word>;

    template <size_type size, Word word = byte>
    using uint_big = math::ubound_big<size, word>;

    using  uint80  = math::ubound<endian::little, 5, uint16>;
    using   int80  = math::bound<endian::little, 5, uint16>;

    using uint128  = math::ubound<endian::little, 2, uint64>;
    using  int128  = math::bound<endian::little, 2, uint64>;

    using uint160  = math::ubound<endian::little, 5, uint32>;
    using  int160  = math::bound<endian::little, 5, uint32>;

    using uint192  = math::ubound<endian::little, 3, uint64>;
    using  int192  = math::bound<endian::little, 3, uint64>;

    using uint224  = math::ubound<endian::little, 7, uint32>;
    using  int224  = math::bound<endian::little, 7, uint32>;

    using uint256  = math::ubound<endian::little, 4, uint64>;
    using  int256  = math::bound<endian::little, 4, uint64>;

    using uint288  = math::ubound<endian::little, 9, uint32>;
    using  int288  = math::bound<endian::little, 9, uint32>;

    using uint320  = math::ubound<endian::little, 5, uint64>;
    using  int320  = math::bound<endian::little, 5, uint64>;

    using uint352  = math::ubound<endian::little, 11, uint32>;
    using  int352  = math::bound<endian::little, 11, uint32>;

    using uint384  = math::ubound<endian::little, 6, uint64>;
    using  int384  = math::bound<endian::little, 6, uint64>;

    using uint416  = math::ubound<endian::little, 13, uint32>;
    using  int416  = math::bound<endian::little, 13, uint32>;

    using uint448  = math::ubound<endian::little, 7, uint64>;
    using  int448  = math::bound<endian::little, 7, uint64>;

    using uint480  = math::ubound<endian::little, 15, uint32>;
    using  int480  = math::bound<endian::little, 15, uint32>;

    using uint512  = math::ubound<endian::little, 8, uint64>;
    using  int512  = math::bound<endian::little, 8, uint64>;

    using uint544  = math::ubound<endian::little, 17, uint32>;
    using  int544  = math::bound<endian::little, 17, uint32>;

    using uint1536 = math::ubound<endian::little, 24, uint64>;
    using  int1536 = math::bound<endian::little, 24, uint64>;

    using uint2048 = math::ubound<endian::little, 32, uint64>;
    using  int2048 = math::bound<endian::little, 32, uint64>;

    using uint3072 = math::ubound<endian::little, 48, uint64>;
    using  int3072 = math::bound<endian::little, 48, uint64>;

    using uint4096 = math::ubound<endian::little, 64, uint64>;
    using  int4096 = math::bound<endian::little, 64, uint64>;

    using uint6144 = math::ubound<endian::little, 96, uint64>;
    using  int6144 = math::bound<endian::little, 96, uint64>;

    using uint8192 = math::ubound<endian::little, 128, uint64>;
    using  int8192 = math::bound<endian::little, 128, uint64>;

    using  uint80_little = uint_little<10>;
    using uint128_little = uint_little<16>;
    using uint160_little = uint_little<20>;
    using uint192_little = uint_little<24>;
    using uint224_little = uint_little<28>;
    using uint256_little = uint_little<32>;
    using uint320_little = uint_little<40>;
    using uint384_little = uint_little<48>;
    using uint448_little = uint_little<56>;
    using uint512_little = uint_little<64>;
    using uint544_little = uint_little<68>;

    using uint1536_little = uint_little<192>;
    using uint2048_little = uint_little<256>;
    using uint3072_little = uint_little<384>;
    using uint4096_little = uint_little<512>;
    using uint6144_little = uint_little<768>;
    using uint8192_little = uint_little<1024>;

    using   int80_little = int_little<10>;
    using  int128_little = int_little<16>;
    using  int160_little = int_little<20>;
    using  int192_little = int_little<24>;
    using  int224_little = int_little<28>;
    using  int256_little = int_little<32>;
    using  int320_little = int_little<40>;
    using  int384_little = int_little<48>;
    using  int448_little = int_little<56>;
    using  int512_little = int_little<64>;
    using  int544_little = int_little<68>;

    using int1536_little = int_little<192>;
    using int2048_little = int_little<256>;
    using int3072_little = int_little<384>;
    using int4096_little = int_little<512>;
    using int6144_little = int_little<768>;
    using int8192_little = int_little<1024>;

    using  uint80_big = uint_big<10>;
    using uint128_big = uint_big<16>;
    using uint160_big = uint_big<20>;
    using uint192_big = uint_big<24>;
    using uint224_big = uint_big<28>;
    using uint256_big = uint_big<32>;
    using uint320_big = uint_big<40>;
    using uint384_big = uint_big<48>;
    using uint448_big = uint_big<56>;
    using uint512_big = uint_big<64>;
    using uint544_big = uint_big<68>;

    using uint1536_big = uint_big<192>;
    using uint2048_big = uint_big<256>;
    using uint3072_big = uint_big<384>;
    using uint4096_big = uint_big<512>;
    using uint6144_big = uint_big<768>;
    using uint8192_big = uint_big<1024>;

    using   int80_big = int_big<10>;
    using  int128_big = int_big<16>;
    using  int160_big = int_big<20>;
    using  int192_big = int_big<24>;
    using  int224_big = int_big<28>;
    using  int256_big = int_big<32>;
    using  int320_big = int_big<40>;
    using  int384_big = int_big<48>;
    using  int448_big = int_big<56>;
    using  int512_big = int_big<64>;
    using  int544_big = int_big<68>;

    using int1536_big = int_big<192>;
    using int2048_big = int_big<256>;
    using int3072_big = int_big<384>;
    using int4096_big = int_big<512>;
    using int6144_big = int_big<768>;
    using int8192_big = int_big<1024>;

    static_assert (IntegralSystem<int64, uint64>);

    static_assert (IntegralSystem<int64_little, uint64_little>);

    static_assert (IntegralSystem<int64_big, uint64_big>);

    static_assert (IntegralSystem<int128, uint128>);
    static_assert (IntegralSystem<int160, uint160>);
    static_assert (IntegralSystem<int256, uint256>);
    static_assert (IntegralSystem<int512, uint512>);

    static_assert (IntegralSystem<int128_big, uint128_big>);
    static_assert (IntegralSystem<int160_big, uint160_big>);
    static_assert (IntegralSystem<int256_big, uint256_big>);
    static_assert (IntegralSystem<int512_big, uint512_big>);

    static_assert (IntegralSystem<int128_little, uint128_little>);
    static_assert (IntegralSystem<int160_little, uint160_little>);
    static_assert (IntegralSystem<int256_little, uint256_little>);
    static_assert (IntegralSystem<int512_little, uint512_little>);

    template <> struct twice<int64> {
        using type = int128;
    };

    template <> struct twice<int64_little> {
        using type = int128_little;
    };

    template <> struct twice<int64_big> {
        using type = int128_big ;
    };

}

