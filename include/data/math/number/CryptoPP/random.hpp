
#pragma once

#include <cryptopp/Z.hpp>
#include <data/math/number/prime.hpp>

namespace data::math::number {

    template <> prime<CryptoPP::Z> is_prime<CryptoPP::Z> (
        random::source &source,
        const CryptoPP::Z &n,
        maybe<unsigned> rounds);

    template <> prime<CryptoPP::Z> generate_random_prime<CryptoPP::Z> (
        random::source &source,
        uint32 digits,
        generate_prime_parameters parameters);
}

