// Copyright (c) 2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <gtest/gtest.h>
#include <data/crypto/RSA.hpp>

namespace data::crypto {

    template <typename N, size_t bits> void test_RSA (random::source &oo, const N &m1, const N &m2) {

        ASSERT_NE (m1, m2);

        using RSA = crypto::RSA<N, bits>;

        // generate keys
        auto secret1 = RSA::generate (oo);
        auto secret2 = RSA::generate (oo);

        EXPECT_TRUE (secret1.valid ());
        EXPECT_TRUE (secret2.valid ());

        EXPECT_NE (secret1, secret2);

        // generate public key
        auto pubkey1 = secret1.to_public ();
        auto pubkey2 = secret2.to_public ();

        EXPECT_NE (pubkey1, pubkey2);

        auto encrypted11 = pubkey1.encrypt (m1);
        auto encrypted12 = pubkey1.encrypt (m2);
        auto encrypted21 = pubkey2.encrypt (m1);
        auto encrypted22 = pubkey2.encrypt (m2);

        EXPECT_NE (encrypted11, encrypted12);
        EXPECT_NE (encrypted11, encrypted21);
        EXPECT_NE (encrypted11, encrypted22);

        EXPECT_EQ (m1, pow_mod (encrypted11, secret1.D, math::nonzero {pubkey1.N}));
        EXPECT_EQ (m2, pow_mod (encrypted12, secret1.D, math::nonzero {pubkey1.N}));

        EXPECT_EQ (m1, pow_mod (encrypted21, secret2.D, math::nonzero {pubkey2.N}));
        EXPECT_EQ (m2, pow_mod (encrypted22, secret2.D, math::nonzero {pubkey2.N}));

        auto decrypted111 = secret1.decrypt (encrypted11, oo);
        auto decrypted112 = secret1.decrypt (encrypted12, oo);

        EXPECT_EQ (m1, decrypted111);
        EXPECT_EQ (m2, decrypted112);

        auto decrypted121 = secret1.decrypt (encrypted21, oo);
        auto decrypted122 = secret1.decrypt (encrypted22, oo);

        EXPECT_NE (m1, decrypted121);
        EXPECT_NE (m2, decrypted122);

        auto decrypted211 = secret2.decrypt (encrypted11, oo);
        auto decrypted212 = secret2.decrypt (encrypted12, oo);

        EXPECT_NE (m1, decrypted211);
        EXPECT_NE (m2, decrypted212);

        auto decrypted221 = secret2.decrypt (encrypted21, oo);
        auto decrypted222 = secret2.decrypt (encrypted22, oo);

        EXPECT_EQ (m1, decrypted221);
        EXPECT_EQ (m2, decrypted222);

    }

    template <typename N, size_t bits>
    struct RSA_test_parameters {
        using number = N;
        constexpr static const size_t digits = bits;
    };

    using RSA_test_cases = ::testing::Types<
        RSA_test_parameters<uint32, 16>,
        RSA_test_parameters<int32, 17>,
        RSA_test_parameters<uint64, 18>,
        RSA_test_parameters<int64, 19>,
        RSA_test_parameters<uint160, 20>,
        RSA_test_parameters<int160, 21>,
        RSA_test_parameters<uint256, 22>,
        RSA_test_parameters<int256, 23>,
        RSA_test_parameters<N_bytes_little, 24>,
        RSA_test_parameters<Z_bytes_BC_little, 25>,
        RSA_test_parameters<N, 26>,
        RSA_test_parameters<Z, 27>,
        RSA_test_parameters<CryptoPP::Z, 28>,
        RSA_test_parameters<OpenSSL::Z, 29>>;

    template <typename N> struct RSATest;

    template <typename N, size_t bits>
    struct RSATest<RSA_test_parameters<N, bits>> : ::testing::Test {
        using number = N;
        constexpr static const size_t digits = bits;
    };

    TYPED_TEST_SUITE (RSATest, RSA_test_cases);

    random::std_random<std::default_random_engine> r_RSA {25767};

    TYPED_TEST (RSATest, RSA) {

        using N = typename TestFixture::number;

        test_RSA<N, TestFixture::digits> (r_RSA, 5, 6);

    }

}

