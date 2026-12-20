// Copyright (c) 2025 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <data/bytes.hpp>
#include <data/tools/lazy_writer.hpp>
#include <data/array.hpp>
#include <data/numbers.hpp>

#include <gtest/gtest.h>

namespace data {

    TEST (Write, Bytes) {

        // write a list of bytes
        EXPECT_EQ (write<bytes> (), bytes {});
        EXPECT_EQ ((write<bytes> (byte (0x76))), bytes {0x76});
        EXPECT_EQ ((write<bytes> (byte (0x76), byte (0x01))), (bytes {0x76, 0x01}));
        EXPECT_EQ ((write<bytes> (byte (0x76), uint32_little (12))), (bytes {0x76, 0x0c, 0x00, 0x00, 0x00}));

        // write to bytes with function
        EXPECT_EQ (write<bytes> ([](auto &&w) {}), bytes {});
        EXPECT_EQ ((write<bytes> ([](auto &&w) { w << byte (0x76); })), bytes {0x76});
        EXPECT_EQ ((write<bytes> ([](auto &&w) { w << byte (0x76) << byte (0x01); })), (bytes {0x76, 0x01}));
        EXPECT_EQ ((write<bytes> ([](auto &&w) { w << byte (0x76) << uint32_little (12); })), (bytes {0x76, 0x0c, 0x00, 0x00, 0x00}));

        // write a size followed by a list of bytes
        EXPECT_EQ (write<bytes> (0), bytes {});
        EXPECT_EQ ((write<bytes> (1, byte (0x76))), bytes {0x76});
        EXPECT_EQ ((write<bytes> (2, byte (0x76), byte (0x01))), (bytes {0x76, 0x01}));
        EXPECT_EQ ((write<bytes> (5, byte (0x76), uint32_little (12))), (bytes {0x76, 0x0c, 0x00, 0x00, 0x00}));

        // test that an exception gets thrown if we write too much or too little
        EXPECT_THROW ((write<bytes> (0, byte (0x76))), exception);
        EXPECT_THROW ((write<bytes> (2, byte (0x76))), exception);


        // TODO check the unusual case of a function that is also serializable.

    }

    TEST (Write, NBytes) {

        // write a list of bytes
        EXPECT_EQ (write<N_bytes_big> (), N_bytes_big ());
        EXPECT_EQ ((write<N_bytes_big> (byte (0x76))), N_bytes_big (0x76));
        EXPECT_EQ ((write<N_bytes_big> (byte (0x76), byte (0x01))), (N_bytes_big (0x7601)));
        EXPECT_EQ ((write<N_bytes_big> (byte (0x76), uint32_little (12))), (N_bytes_big (0x760c000000)));

        // write to bytes with function
        EXPECT_EQ (write<N_bytes_big> ([](auto &&w) {}), N_bytes_big {});
        EXPECT_EQ ((write<N_bytes_big> ([](auto &&w) { w << byte (0x76); })), N_bytes_big (0x76));
        EXPECT_EQ ((write<N_bytes_big> ([](auto &&w) { w << byte (0x76) << byte (0x01); })), (N_bytes_big (0x7601)));
        EXPECT_EQ ((write<N_bytes_big> ([](auto &&w) { w << byte (0x76) << uint32_little (12); })), (N_bytes_big (0x760c000000)));

        // write a size followed by a list of bytes
        EXPECT_EQ (write<N_bytes_big> (0), N_bytes_big {});
        EXPECT_EQ ((write<N_bytes_big> (1, byte (0x76))), N_bytes_big (0x76));
        EXPECT_EQ ((write<N_bytes_big> (2, byte (0x76), byte (0x01))), (N_bytes_big (0x7601)));
        EXPECT_EQ ((write<N_bytes_big> (5, byte (0x76), uint32_little (12))), (N_bytes_big (0x760c000000)));

        // test that an exception gets thrown if we write too much or too little
        EXPECT_THROW ((write<N_bytes_big> (0, byte (0x76))), exception);
        EXPECT_THROW ((write<N_bytes_big> (2, byte (0x76))), exception);
    }
/*
    TEST (Write, Array) {

        EXPECT_EQ (write<byte_array<0>> (), byte_array<0> {});
        EXPECT_EQ ((write<byte_array<1>> (byte (0x76))), byte_array<1> {0x76});
        EXPECT_EQ ((write<byte_array<2>> (byte (0x76), byte (0x01))), (byte_array<2> {0x76, 0x01}));
        EXPECT_EQ ((write<byte_array<5>> (byte (0x76), uint32_little (12))), (byte_array<5> {0x76, 0x0c, 0x00, 0x00, 0x00}));

        // write to bytes with function
        EXPECT_EQ (write<byte_array<0>> ([](auto &&w) {}), byte_array<0> {});
        EXPECT_EQ ((write<byte_array<1>> ([](auto &&w) { w << byte (0x76); })), byte_array<1> {0x76});
        EXPECT_EQ ((write<byte_array<2>> ([](auto &&w) { w << byte (0x76) << byte (0x01); })), (byte_array<2> {0x76, 0x01}));
        EXPECT_EQ ((write<byte_array<5>> ([](auto &&w) { w << byte (0x76) << uint32_little (12); })), (byte_array<5> {0x76, 0x0c, 0x00, 0x00, 0x00}));

        // test that an exception gets thrown if we write too much or too little
        EXPECT_THROW ((write<byte_array<0>> (byte (0x76))), exception);
        EXPECT_THROW ((write<byte_array<2>> (byte (0x76))), exception);

    }

    TEST (Write, UInt) {

        EXPECT_EQ (write<uint_big<0>> (), uint_big<0> {});
        EXPECT_EQ ((write<uint_big<1>> (byte (0x76))), uint_big<1> {"76"});
        EXPECT_EQ ((write<uint_big<2>> (byte (0x76), byte (0x01))), (uint_big<2> {"7601"}));
        EXPECT_EQ ((write<uint_big<5>> (byte (0x76), uint32_little (12))), (uint_big<5> {"760c000000"}));

        // write to bytes with function
        EXPECT_EQ (write<uint_big<0>> ([](auto &&w) {}), bytes {});
        EXPECT_EQ ((write<uint_big<1>> ([](auto &&w) { w << byte (0x76); })), bytes {"76"});
        EXPECT_EQ ((write<uint_big<2>> ([](auto &&w) { w << byte (0x76) << byte (0x01); })), (bytes {"7601"}));
        EXPECT_EQ ((write<uint_big<5>> ([](auto &&w) { w << byte (0x76) << uint32_little (12); })), (bytes {76, 0x0c, 0x00, 0x00, 0x00}));

        // test that an exception gets thrown if we write too much or too little
        EXPECT_THROW ((write<uint_big<0>> (byte (0x76))), exception);
        EXPECT_THROW ((write<uint_big<2>> (byte (0x76))), exception);

    }*/

    template <typename Word, typename Bytes>
    struct bytestring_test_types
    {
        using word = Word;
        using bytes = Bytes;
    };

    using bytestring_test_types_list = testing::Types<
        bytestring_test_types<byte, bytestring<byte>>,
        bytestring_test_types<byte, math::N_bytes<endian::big, byte>>,

        bytestring_test_types<unsigned short, bytestring<unsigned short>>,
        bytestring_test_types<unsigned short, math::N_bytes<endian::big, unsigned short>>,

        bytestring_test_types<unsigned, bytestring<unsigned>>,
        bytestring_test_types<unsigned, math::N_bytes<endian::big, unsigned>>
    >;

    template <typename T>
    class bytestring_write_test : public testing::Test
    {
    public:
        using word = typename T::word;
        using bytes = typename T::bytes;
    };

    TYPED_TEST_SUITE (bytestring_write_test, bytestring_test_types_list);

    TYPED_TEST (bytestring_write_test, empty) {
        using bytes = typename TestFixture::bytes;

        auto result = write<bytes> ();

        EXPECT_TRUE (result.empty ());
    }

    TYPED_TEST (bytestring_write_test, copy) {
        using word = typename TestFixture::word;
        using bytes = typename TestFixture::bytes;

        bytes original {std::vector<word> {1, 2, 3, 4}};

        auto result = write<bytes> (original);

        EXPECT_TRUE (std::ranges::equal (result, original));
    }

    TYPED_TEST (bytestring_write_test, concatenate) {
        using word = typename TestFixture::word;
        using bytes = typename TestFixture::bytes;

        bytes a {std::vector<word> {1, 2}};
        bytes b {std::vector<word> {3, 4}};

        auto result = write<bytes> (a, b);

        EXPECT_TRUE (std::ranges::equal (
            result,
            std::vector<word> {1, 2, 3, 4}
        ));
    }

    // these test has to do with an important bug that we found in lazy_writer
    TEST (Write, LazyWriter) {
        bytes result;
        lazy_writer writer {result, 1};

        std::array<byte, 2> data {};
        writer.write (data.data (), data.size ());

        EXPECT_EQ (writer.Written, 2);
    }

    TEST (Write, LazyWriter2) {
        bytes result;
        {
            lazy_writer writer {result};
        }
        EXPECT_EQ (result, bytes {});
    }

    TEST (Write, LazyWriter3) {
        EXPECT_EQ (write<bytes> (0), bytes {});
    }

}


