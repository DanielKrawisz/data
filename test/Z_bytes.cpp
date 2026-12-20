// Copyright (c) 2019-2020 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <data/numbers.hpp>
#include <data/list.hpp>

#include <gtest/gtest.h>

namespace data {

    TEST (Zbytes, Construct1) {
        auto test = []<typename T> {
            // Construct the values using integral types.
            T zero_0 (0);
            T zero_1 (0u);
            T zero_2 (std::uint8_t {0});

            T one_0 (1);
            T one_1 (1u);
            T one_2 (std::uint8_t {1});

            T two_0 (2);
            T two_1 (2u);
            T two_2 (std::uint8_t {2});

            // Construct the values using string literals.
            T zero_string ("0");
            T one_string ("1");
            T two_string ("2");

            // Construct the values using lists of bytes.
            T zero_bytes_1 {0x00};
            T one_bytes_1 {0x01};
            T two_bytes_1 {0x02};
            T zero_bytes_2 {0x00, 0x00};
            T one_bytes_2 {0x01, 0x00};
            T two_bytes_2 {0x02, 0x00};

            // All constructions of zero should be equal.
            EXPECT_EQ (zero_0, zero_1);
            EXPECT_EQ (zero_0, zero_2);
            EXPECT_EQ (zero_0, zero_string);
            EXPECT_EQ (zero_0, zero_bytes_1);
            EXPECT_EQ (zero_0, zero_bytes_2);

            // All constructions of one should be equal.
            EXPECT_EQ (one_0, one_1);
            EXPECT_EQ (one_0, one_2);
            EXPECT_EQ (one_0, one_string);
            EXPECT_EQ (one_0, one_bytes_1);
            EXPECT_EQ (one_0, one_bytes_2);

            // All constructions of two should be equal.
            EXPECT_EQ (two_0, two_1);
            EXPECT_EQ (two_0, two_2);
            EXPECT_EQ (two_0, two_string);
            EXPECT_EQ (two_0, two_bytes_1);
            EXPECT_EQ (two_0, two_bytes_2);

            // Different values should not be equal.
            EXPECT_NE (zero_0, one_0);
            EXPECT_NE (zero_0, two_0);
            EXPECT_NE (one_0, two_0);
        };

        test.template operator()<N_bytes_little> ();
        test.template operator()<Z_bytes_little> ();
        test.template operator()<Z_bytes_BC_little> ();
    }

    TEST (ZBytes, Construct2) {

        auto zb0 = Z_bytes_big (byte (0));

        EXPECT_EQ (zb0.size (), 0);
        EXPECT_EQ (minimal_size (zb0), 0);

        // positive numbers
        EXPECT_EQ ((bytes (zb0)), bytes {});

        EXPECT_EQ ((bytes (Z_bytes_big (int8 (0)))), (bytes {}));
        EXPECT_EQ ((bytes (Z_bytes_big (int64 (0)))), (bytes {}));
        EXPECT_EQ ((bytes (Z_bytes_big (uint64 (0)))), (bytes {}));

        EXPECT_EQ ((bytes (Z_bytes_big (byte (1)))), (bytes {0x01}));
        EXPECT_EQ ((bytes (Z_bytes_big (int8 (1)))), (bytes {0x01}));
        EXPECT_EQ ((bytes (Z_bytes_big (int64 (1)))), (bytes {0x01}));
        EXPECT_EQ ((bytes (Z_bytes_big (uint64 (1)))), (bytes {0x01}));

        EXPECT_EQ ((bytes (Z_bytes_big (byte (0x80)))), (bytes {0x00, 0x80}));
        EXPECT_EQ ((bytes (Z_bytes_big (uint64 (0x80)))), (bytes {0x00, 0x80}));

        EXPECT_EQ ((bytes (Z_bytes_big (byte (0xff)))), (bytes {0x00, 0xff}));
        EXPECT_EQ ((bytes (Z_bytes_big (uint64 (0xff)))), (bytes {0x00, 0xff}));

        EXPECT_EQ ((bytes (Z_bytes_big (uint16 (0x0100)))), (bytes {0x01, 0x00}));
        EXPECT_EQ ((bytes (Z_bytes_big (uint64 (0x0100)))), (bytes {0x01, 0x00}));

        EXPECT_EQ ((bytes (Z_bytes_big (uint16 (0x0102)))), (bytes {0x01, 0x02}));
        EXPECT_EQ ((bytes (Z_bytes_big (uint64 (0x0102)))), (bytes {0x01, 0x02}));

        EXPECT_EQ ((bytes (Z_bytes_big (uint16 (0x8003)))), (bytes {0x00, 0x80, 0x03}));
        EXPECT_EQ ((bytes (Z_bytes_big (uint64 (0x8003)))), (bytes {0x00, 0x80, 0x03}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (byte (0)))), (bytes {}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int8 (0)))), (bytes {}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int64 (0)))), (bytes {}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint64 (0)))), (bytes {}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (byte (1)))), (bytes {0x01}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int8 (1)))), (bytes {0x01}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int64 (1)))), (bytes {0x01}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint64 (1)))), (bytes {0x01}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (byte (0x80)))), (bytes {0x00, 0x80}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint64 (0x80)))), (bytes {0x00, 0x80}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (byte (0xff)))), (bytes {0x00, 0xff}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint64 (0xff)))), (bytes {0x00, 0xff}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint16 (0x0100)))), (bytes {0x01, 0x00}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint64 (0x0100)))), (bytes {0x01, 0x00}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint16 (0x0102)))), (bytes {0x01, 0x02}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint64 (0x0102)))), (bytes {0x01, 0x02}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint16 (0x8003)))), (bytes {0x00, 0x80, 0x03}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (uint64 (0x8003)))), (bytes {0x00, 0x80, 0x03}));

        // negatives
        EXPECT_EQ ((bytes (Z_bytes_big (int8 (-1)))), (bytes {0xff}));
        EXPECT_EQ ((bytes (Z_bytes_big (int16 (-1)))), (bytes {0xff}));
        EXPECT_EQ ((bytes (Z_bytes_big (int64 (-1)))), (bytes {0xff}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (int8 (-1)))), (bytes {0x81}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int16 (-1)))), (bytes {0x81}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int64 (-1)))), (bytes {0x81}));

        EXPECT_EQ ((bytes (Z_bytes_big (int8 (-127)))), (bytes {0x81}));
        EXPECT_EQ ((bytes (Z_bytes_big (int16 (-127)))), (bytes {0x81}));
        EXPECT_EQ ((bytes (Z_bytes_big (int64 (-127)))), (bytes {0x81}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (int8 (-127)))), (bytes {0xff}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int16 (-127)))), (bytes {0xff}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int64 (-127)))), (bytes {0xff}));

        EXPECT_EQ ((bytes (Z_bytes_big (int8 (-128)))), (bytes {0x80}));
        EXPECT_EQ ((bytes (Z_bytes_big (int16 (-128)))), (bytes {0x80}));
        EXPECT_EQ ((bytes (Z_bytes_big (int64 (-128)))), (bytes {0x80}));

        EXPECT_EQ ((bytes (Z_bytes_BC_big (int8 (-128)))), (bytes {0x80, 0x80}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int16 (-128)))), (bytes {0x80, 0x80}));
        EXPECT_EQ ((bytes (Z_bytes_BC_big (int64 (-128)))), (bytes {0x80, 0x80}));
    }

    TEST (ZBytes, ZBytesToHexString) {
        
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big::read ("0")), std::string ("0x"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big::read ("-1")), std::string ("0xff"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big::read ("-2")), std::string ("0xfe"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big::read ("127")), std::string ("0x7f"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big::read ("128")), std::string ("0x0080"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big::read ("-128")), std::string ("0x80"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big::read ("-129")), std::string ("0xff7f"));
        
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little::read ("0")), std::string ("0x"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little::read ("-1")), std::string ("0xff"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little::read ("-2")), std::string ("0xfe"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little::read ("127")), std::string ("0x7f"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little::read ("128")), std::string ("0x0080"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little::read ("-128")), std::string ("0x80"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little::read ("-129")), std::string ("0xff7f"));

        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big ("0")), std::string ("0x"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big ("-1")), std::string ("0xff"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big ("-2")), std::string ("0xfe"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big ("127")), std::string ("0x7f"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big ("128")), std::string ("0x0080"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big ("-128")), std::string ("0x80"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_big ("-129")), std::string ("0xff7f"));

        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little ("0")), std::string ("0x"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little ("-1")), std::string ("0xff"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little ("-2")), std::string ("0xfe"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little ("127")), std::string ("0x7f"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little ("128")), std::string ("0x0080"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little ("-128")), std::string ("0x80"));
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower> (Z_bytes_little ("-129")), std::string ("0xff7f"));

        EXPECT_EQ (byte_slice (Z_bytes_big ("0")), *encoding::hex::read (""));
        EXPECT_EQ (byte_slice (Z_bytes_big ("-1")), *encoding::hex::read ("ff"));
        EXPECT_EQ (byte_slice (Z_bytes_big ("-2")), *encoding::hex::read ("fe"));
        EXPECT_EQ (byte_slice (Z_bytes_big ("127")), *encoding::hex::read ("7f"));
        EXPECT_EQ (byte_slice (Z_bytes_big ("128")), *encoding::hex::read ("0080"));
        EXPECT_EQ (byte_slice (Z_bytes_big ("-128")), *encoding::hex::read ("80"));
        EXPECT_EQ (byte_slice (Z_bytes_big ("-129")), *encoding::hex::read ("ff7f"));

        EXPECT_EQ (byte_slice (Z_bytes_little ("0")), *encoding::hex::read (""));
        EXPECT_EQ (byte_slice (Z_bytes_little ("-1")), *encoding::hex::read ("ff"));
        EXPECT_EQ (byte_slice (Z_bytes_little ("-2")), *encoding::hex::read ("fe"));
        EXPECT_EQ (byte_slice (Z_bytes_little ("127")), *encoding::hex::read ("7f"));
        EXPECT_EQ (byte_slice (Z_bytes_little ("128")), *encoding::hex::read ("8000"));
        EXPECT_EQ (byte_slice (Z_bytes_little ("-128")), *encoding::hex::read ("80"));
        EXPECT_EQ (byte_slice (Z_bytes_little ("-129")), *encoding::hex::read ("7fff"));
        
    }

    TEST (ZBytes, StringToZBytes) {
        
        EXPECT_NO_THROW (Z_bytes_big {});
        EXPECT_NO_THROW (Z_bytes_big {N {}});
        EXPECT_NO_THROW (Z_bytes_big {Z {}});
        EXPECT_THROW (Z_bytes_big {""}, exception);
        EXPECT_NO_THROW (Z_bytes_big {"-1"});
        EXPECT_THROW (Z_bytes_big {"-0x01"}, exception);
        EXPECT_NO_THROW (Z_bytes_big {"0x00"});
        EXPECT_NO_THROW (Z_bytes_big {"0xff"});
        
        EXPECT_NO_THROW (Z_bytes_little {});
        EXPECT_NO_THROW (Z_bytes_little {N {}});
        EXPECT_NO_THROW (Z_bytes_little {Z {}});
        EXPECT_THROW (Z_bytes_little {""}, exception);
        EXPECT_NO_THROW (Z_bytes_little {"-1"});
        EXPECT_THROW (Z_bytes_little {"-0x01"}, exception);
        EXPECT_NO_THROW (Z_bytes_big {"0x00"});
        EXPECT_NO_THROW (Z_bytes_big {"0xff"});
        
    }
    
    TEST (ZBytes, ZeroSize) {
        
        EXPECT_EQ (Z_bytes_big::read ("0x").size (), 0);
        EXPECT_EQ (Z_bytes_big::read ("0x00").size (), 1);
        EXPECT_EQ (Z_bytes_big::read ("0x000000").size (), 3);
        
        EXPECT_EQ (Z_bytes_little::read ("0x").size (), 0);
        EXPECT_EQ (Z_bytes_little::read ("0x00").size (), 1);
        EXPECT_EQ (Z_bytes_little::read ("0x000000").size (), 3);
        
    }

    TEST (ZBytes, ZeroAndNegativeZBytes) {
        
        EXPECT_EQ (Z_bytes_big ("0x"), Z_bytes_big (0));
        EXPECT_EQ (Z_bytes_big ("0x00"), Z_bytes_big (0));
        EXPECT_EQ (Z_bytes_big ("0x000000"), Z_bytes_big (0));
        EXPECT_EQ (Z_bytes_little ("0x"), Z_bytes_little (0));
        EXPECT_EQ (Z_bytes_little ("0x00"), Z_bytes_little (0));
        EXPECT_EQ (Z_bytes_little ("0x000000"), Z_bytes_little (0));
        
        EXPECT_EQ (Z_bytes_big ("0x01"), Z_bytes_big (1));
        EXPECT_EQ (Z_bytes_big ("0x0001"), Z_bytes_big (1));
        EXPECT_EQ (Z_bytes_big ("0x00000001"), Z_bytes_big (1));
        EXPECT_EQ (Z_bytes_little ("0x01"), Z_bytes_little (1));
        EXPECT_EQ (Z_bytes_little ("0x0001"), Z_bytes_little (1));
        EXPECT_EQ (Z_bytes_little ("0x00000001"), Z_bytes_little (1));
        
        EXPECT_EQ (Z_bytes_big ("0xff"), Z_bytes_big (-1));
        EXPECT_EQ (Z_bytes_big ("0xffff"), Z_bytes_big (-1));
        EXPECT_EQ (Z_bytes_big ("0xffffff"), Z_bytes_big (-1));
        EXPECT_EQ (Z_bytes_little ("0xff"), Z_bytes_little (-1));
        EXPECT_EQ (Z_bytes_little ("0xffff"), Z_bytes_little (-1));
        EXPECT_EQ (Z_bytes_little ("0xffffff"), Z_bytes_little (-1));
        
    }

    TEST (ZBytes, ZBytesIncrement) {
        
        auto zb0 = Z_bytes_big::read ("0x");
        auto zb1 = Z_bytes_big::read ("0x00");
        auto zb3 = Z_bytes_big::read ("0x000000");
        
        auto zl0 = Z_bytes_little::read ("0x");
        auto zl1 = Z_bytes_little::read ("0x00");
        auto zl3 = Z_bytes_little::read ("0x000000");
        
        EXPECT_EQ (++zb0, Z_bytes_big {1});
        EXPECT_EQ (++zb1, Z_bytes_big {1});
        EXPECT_EQ (++zb3, Z_bytes_big {1});
        
        EXPECT_EQ (++zl0, Z_bytes_little {1});
        EXPECT_EQ (++zl1, Z_bytes_little {1});
        EXPECT_EQ (++zl3, Z_bytes_little {1});
        
    }
    
    TEST (ZBytes, ZBytesDecrement) {
        
        auto zb0 = Z_bytes_big::read ("0x");
        auto zb1 = Z_bytes_big::read ("0x00");
        auto zb3 = Z_bytes_big::read ("0x000000");
        
        auto zl0 = Z_bytes_little::read ("0x");
        auto zl1 = Z_bytes_little::read ("0x00");
        auto zl3 = Z_bytes_little::read ("0x000000");
        
        EXPECT_EQ (--zb0, Z_bytes_big (-1));
        EXPECT_EQ (--zb1, Z_bytes_big (-1));
        EXPECT_EQ (--zb3, Z_bytes_big (-1));
        
        EXPECT_EQ (--zl0, Z_bytes_little (-1));
        EXPECT_EQ (--zl1, Z_bytes_little (-1));
        EXPECT_EQ (--zl3, Z_bytes_little (-1));
        
    }

    TEST (ZBytes, ZBytesToString) {
        
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_big::read ("1")), std::string {"1"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_little::read ("1")), std::string {"1"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_big::read ("23")), std::string {"23"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_little::read ("23")), std::string{"23"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_big::read ("5704566599993321")), std::string {"5704566599993321"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_little::read ("5704566599993321")), std::string {"5704566599993321"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_big::read ("-1")), std::string {"-1"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_little::read ("-1")), std::string {"-1"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_big::read ("-3393939987200333")), std::string {"-3393939987200333"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_little::read ("-3393939987200333")), std::string {"-3393939987200333"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_big::read ("0xf3f13ac4ac86b3")), std::string {"-3393939987200333"});
        EXPECT_EQ (encoding::signed_decimal::write (Z_bytes_little::read ("0xf3f13ac4ac86b3")), std::string {"-3393939987200333"});
        
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_big::read ("1")), std::string {"0x01"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_little::read ("1")), std::string {"0x01"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_big::read ("23")), std::string {"0x17"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_little::read ("23")), std::string {"0x17"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_big::read ("5704566599993321")), std::string {"0x144445e9ca47e9"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_little::read ("5704566599993321")), std::string {"0x144445e9ca47e9"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_big::read ("-1")), std::string {"0xff"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_little::read ("-1")), std::string {"0xff"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_big::read ("-3393939987200333")), std::string {"0xf3f13ac4ac86b3"});
        EXPECT_EQ (encoding::hexidecimal::write<hex_case::lower>
            (Z_bytes_little::read ("-3393939987200333")), std::string {"0xf3f13ac4ac86b3"});
        
    }

    TEST (ZBytes, ZBytesOnesAndTwos) {

        EXPECT_EQ (Z_bytes_big (Z_bytes_BC_big (Z_bytes_big (1145))), Z_bytes_big (1145));
        EXPECT_EQ (Z_bytes_big (Z_bytes_BC_big (Z_bytes_big (916))), Z_bytes_big (916));
        EXPECT_EQ (Z_bytes_big (Z_bytes_BC_big (Z_bytes_big (229))), Z_bytes_big (229));

        EXPECT_EQ (Z_bytes_little (Z_bytes_BC_little (Z_bytes_little (1145))), Z_bytes_little (1145));
        EXPECT_EQ (Z_bytes_little (Z_bytes_BC_little (Z_bytes_little (916))), Z_bytes_little (916));
        EXPECT_EQ (Z_bytes_little (Z_bytes_BC_little (Z_bytes_little (229))), Z_bytes_little (229));

        EXPECT_EQ (Z_bytes_BC_big (Z_bytes_big (Z_bytes_BC_big (1145))), Z_bytes_BC_big (1145));
        EXPECT_EQ (Z_bytes_BC_big (Z_bytes_big (Z_bytes_BC_big (916))), Z_bytes_BC_big (916));
        EXPECT_EQ (Z_bytes_BC_big (Z_bytes_big (Z_bytes_BC_big (229))), Z_bytes_BC_big (229));

        EXPECT_EQ (Z_bytes_BC_little (Z_bytes_little (Z_bytes_BC_little (1145))), Z_bytes_BC_little (1145));
        EXPECT_EQ (Z_bytes_BC_little (Z_bytes_little (Z_bytes_BC_little (916))), Z_bytes_BC_little (916));
        EXPECT_EQ (Z_bytes_BC_little (Z_bytes_little (Z_bytes_BC_little (229))), Z_bytes_BC_little (229));
    }

    TEST (ZBytes, ZBytesZero) {
        list<string> ones_zeros {"0", "0x", "0x00", "0x0000"};
        list<string> twos_zeros {"0", "0x", "0x00", "0x0000", "0x80", "0x8000"};

        for (const string &str : ones_zeros) {
            auto zb = Z_bytes_big::read (str);
            auto zl = Z_bytes_little::read (str);

            EXPECT_EQ (zb, 0);
            EXPECT_EQ (data::sign (zb), math::zero);

            EXPECT_EQ (zl, 0);
            EXPECT_EQ (data::sign (zl), math::zero);

            EXPECT_EQ (data::abs (zb), 0);
            EXPECT_EQ (data::abs (zl), 0);

            EXPECT_EQ (encoding::signed_decimal::write (zb), "0");
            EXPECT_EQ (encoding::signed_decimal::write (zl), "0");
        }

        for (const string &str : twos_zeros) {
            auto zb = Z_bytes_BC_big (str);
            auto zl = Z_bytes_BC_little (str);

            EXPECT_EQ (zb, 0) << "expected " << std::hex << zb << " to be zero.";
            EXPECT_EQ (data::sign (zb), math::zero);

            EXPECT_EQ (zl, 0);
            EXPECT_EQ (data::sign (zl), math::zero);

            EXPECT_EQ (data::abs (zb), 0);
            EXPECT_EQ (data::abs (zl), 0);

            auto write_zb = encoding::signed_decimal::write (zb);
            auto write_zl = encoding::signed_decimal::write (zl);
            EXPECT_EQ (write_zb, "0") << "expected " << std::hex << zb << " to write as 0 but got " << write_zb;
            EXPECT_EQ (write_zl, "0") << "expected " << std::hex << zl << " to write as 0 but got " << write_zl;
        }
    }
    
}

