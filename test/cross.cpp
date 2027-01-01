// Copyright (c) 2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <data/cross.hpp>
#include <data/list.hpp>

#include <gtest/gtest.h>

namespace data {

    TEST (cross, default_constructor) {
        cross<int> x;

        EXPECT_EQ (x.size (), 0);
        EXPECT_TRUE (x.empty ());
    }

    TEST (cross, fill_constructor) {
        cross<int> x (5, 42);

        ASSERT_EQ (x.size (), 5);

        for (size_t i = 0; i < x.size (); ++i)
            EXPECT_EQ (x[i], 42);
    }

    TEST (cross, function_constructor) {
        cross<int> x (5, [] (size_t i) {
            return int (i * 2);
        });

        ASSERT_EQ (x.size (), 5);

        for (size_t i = 0; i < x.size (); ++i)
            EXPECT_EQ (x[i], int (i * 2));
    }

    TEST (cross, range_constructor) {
        cross<int> x (3, 8, [] (size_t i) {
            return int (i * 2);
        });

        ASSERT_EQ (x.size (), 5);

        for (size_t i = 0; i < x.size (); ++i)
            EXPECT_EQ (x[i], int ((i + 3) * 2));
    }

    TEST (cross, interval_constructor) {
        cross<int> x (2, 11, 3, [] (size_t i) {
            return int (i * 2);
        });

        ASSERT_EQ (x.size (), 3);

        EXPECT_EQ (x[0], 4);
        EXPECT_EQ (x[1], 10);
        EXPECT_EQ (x[2], 16);
    }

    TEST(cross, construct_sequence) {
        list<int> l {1, 2, 3};

        auto x = cross<int>::from (l);

        EXPECT_EQ (data::size (x), 3);
        EXPECT_EQ (x[0], 1);
        EXPECT_EQ (x[1], 2);
        EXPECT_EQ (x[2], 3);
    }

    TEST(cross, construct_iterable) {
        std::vector<int> v {1, 2, 3};

        auto x = cross<int>::from (v);

        EXPECT_EQ (data::size (x), 3);
        EXPECT_EQ (x[0], 1);
        EXPECT_EQ (x[1], 2);
        EXPECT_EQ (x[2], 3);
    }

    TEST(cross, lift_sequence) {
        list<int> l {1, 2, 3};

        auto x = cross<int>::lift (
            [](int n) { return n * 2; },
                                   l
        );

        EXPECT_EQ (data::size (x), 3);
        EXPECT_EQ (x[0], 2);
        EXPECT_EQ (x[1], 4);
        EXPECT_EQ (x[2], 6);
    }

    TEST(cross, lift_iterable) {
        std::vector<int> v {1, 2, 3};

        auto x = cross<int>::lift (
            [](int n) { return n * 2; },
                                   v
        );

        EXPECT_EQ (data::size (x), 3);
        EXPECT_EQ (x[0], 2);
        EXPECT_EQ (x[1], 4);
        EXPECT_EQ (x[2], 6);
    }
}
