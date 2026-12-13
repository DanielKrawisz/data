
#pragma once

#include <openssl/Z.hpp>
#include <openssl/random.hpp>

#include <data/math/number/prime.hpp>

namespace data::math::number {

    template <> prime<OpenSSL::Z> is_prime<OpenSSL::Z> (
        random::source &source,
        const OpenSSL::Z &n,
        maybe<unsigned> rounds);

    template <> prime<OpenSSL::Z> generate_random_prime<OpenSSL::Z> (
        random::source &source,
        uint32 digits,
        generate_prime_parameters parameters);
}

