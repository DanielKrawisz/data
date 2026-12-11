// Copyright (c) 2019 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <data/numbers.hpp>
#include <data/math/algebra/GF2X.hpp>

#include <gtest/gtest.h>

namespace data::math {

    template <typename T>
    class GF2Test : public testing::Test
    {
    public:
        using uint = T;
        using field = GF2<0b1011u, uint>;
    };

    using GF2Types = testing::Types<
        uint32,
        uint64,
        uint128,
        uint160,
        uint256>;

    TYPED_TEST_SUITE (GF2Test, GF2Types);

    TYPED_TEST (GF2Test, addition)
    {
        using field = typename TestFixture::field;
        using uint = typename TestFixture::uint;

        for (unsigned a = 0; a < 8; ++a)
            for (unsigned b = 0; b < 8; ++b)
            {
                field x { uint (a) };
                field y { uint (b) };

                EXPECT_EQ ((x + y).Value, uint (a ^ b)) << "expected " << x.Value << " + " << y.Value << " -> " << (a ^ b) << " but got " << (x + y).Value;
                EXPECT_EQ ((x - y).Value, uint (a ^ b));
                EXPECT_EQ ((-x).Value, uint (a));
            }
    }

    TYPED_TEST (GF2Test, multiplication)
    {
        using field = typename TestFixture::field;
        using uint = typename TestFixture::uint;

        constexpr unsigned expected[8][8] =
        {
            { 0, 0, 0, 0, 0, 0, 0, 0 },
            { 0, 1, 2, 3, 4, 5, 6, 7 },
            { 0, 2, 4, 6, 3, 1, 7, 5 },
            { 0, 3, 6, 5, 7, 4, 1, 2 },
            { 0, 4, 3, 7, 6, 2, 5, 1 },
            { 0, 5, 1, 4, 2, 7, 3, 6 },
            { 0, 6, 7, 1, 5, 3, 2, 4 },
            { 0, 7, 5, 2, 1, 6, 4, 3 }
        };

        for (unsigned a = 0; a < 8; ++a)
            for (unsigned b = 0; b < 8; ++b)
            {
                field x { uint (a) };
                field y { uint (b) };

                EXPECT_EQ ((x * y).Value, uint (expected[a][b]));
            }
    }

    TYPED_TEST (GF2Test, inverse)
    {
        using field = typename TestFixture::field;
        using uint = typename TestFixture::uint;

        constexpr unsigned expected[8] =
        {
            0, 1, 5, 6, 7, 2, 3, 4
        };

        for (unsigned a = 1; a < 8; ++a)
        {
            field x { uint (a) };
            field y = ~x;

            EXPECT_EQ (y.Value, uint (expected[a])) << "expected ~" << x.Value << " -> " << uint (expected[a]) << " but got " << y.Value;
            EXPECT_EQ ((x * y).Value, uint (1));
        }
    }

    TYPED_TEST (GF2Test, evaluation)
    {
        using field = typename TestFixture::field;
        using uint = typename TestFixture::uint;

        field x { uint (2) };

        field f { uint (0b110) };
        field g { uint (0b101) };

        EXPECT_EQ (f (x).Value, uint (6));
        EXPECT_EQ (g (x).Value, uint (5));
    }

    TYPED_TEST (GF2Test, reduction)
    {
        using field = typename TestFixture::field;
        using uint = typename TestFixture::uint;

        EXPECT_EQ (field::reduce (uint (0b1011)), uint (0));
        EXPECT_EQ (field::reduce (uint (0b1000)), uint (0b011));
        EXPECT_EQ (field::reduce (uint (0b1101)), uint (0b110));
    }

}
