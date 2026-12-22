
#include <data/math/number/CryptoPP/random.hpp>
#include <cryptopp/nbtheory.h>
#include <cryptopp/random.hpp>

namespace data::math::number {

    template <> prime<CryptoPP::Z> is_prime<CryptoPP::Z> (
        random::source &source,
        const CryptoPP::Z &n,
        maybe<unsigned> rounds
    ) {
        if (n < 2)
            return {};

        if (CryptoPP::IsSmallPrime (n))
            return {n, certain};

        CryptoPP::to_crypto_pp_RNG rng {source};

        if (!CryptoPP::SmallDivisorsTest (n))
            return {};

        return CryptoPP::RabinMillerTest (rng, n, *rounds) ? prime<CryptoPP::Z> {n, probable}: prime<CryptoPP::Z> {};
    }

    template <> prime<CryptoPP::Z> generate_random_prime<CryptoPP::Z> (
        random::source &source,
        uint32 digits,
        generate_prime_parameters parameters
    ) {
        if (digits < (parameters.Safe ? 3 : 2))
            throw exception {} << "insufficient prime bit length";

        CryptoPP::to_crypto_pp_RNG rng {source};

        unsigned actual_rounds = bool (parameters.Rounds) ? *parameters.Rounds : DefaultMillerRabinTrials;

        auto generate_candidate = [&] (uint32 bits) -> CryptoPP::Z {
            CryptoPP::Z min = 1;
            min <<= bits - 1;

            CryptoPP::Z max = min;
            max <<= 1;
            --max;

            CryptoPP::Z candidate;
            candidate.Randomize (rng, min, max);
            candidate.SetBit (0);

            return candidate;
        };

        while (true) {
            CryptoPP::Z p;

            if (parameters.Safe) {
                // A safe prime has the form p = 2q + 1,
                // where both p and q are prime.
                CryptoPP::Z q = generate_candidate (digits - 1);
                p = 2 * q + 1;

                if (!CryptoPP::IsSmallPrime (q) && (!CryptoPP::SmallDivisorsTest (q) ||
                    !CryptoPP::RabinMillerTest (rng, q, actual_rounds)))
                    continue;
            } else {
                p = generate_candidate (digits);
            }

            if (CryptoPP::IsSmallPrime (p))
                return {p, probable};

            if (!CryptoPP::SmallDivisorsTest (p))
                continue;

            if (CryptoPP::RabinMillerTest (
                rng, p, actual_rounds))
                return {p, probable};
        }
    }
}
