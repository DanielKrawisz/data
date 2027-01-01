
#pragma once

#include <cryptopp/random.hpp>

#include <data/math/number/prime.hpp>
#include <cryptopp/nbtheory.h>

namespace data::math::number {

    template <> prime<CryptoPP::Z> inline generate_Maurer<CryptoPP::Z> (
        random::source &source,
        uint32 digits
    ) {
        CryptoPP::to_crypto_pp_RNG rng {source};

        return {CryptoPP::Z {CryptoPP::MaurerProvablePrime (rng, digits)}, certain};
    }

    template <Number N>
    prime<N> inline generate_Maurer (
        random::source &source,
        uint32 digits
    ) {
        return prime<N> (generate_Maurer<CryptoPP::Z> (source, digits).Value);
    }
}

