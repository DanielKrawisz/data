
// data/random/NTL.hpp

#pragma once

#include <data/math/number/NTL/Z.hpp>
#include <data/math/number/prime.hpp>
#include <NTL/random.hpp>

namespace data::math::number {

    template <> prime<N> inline is_prime<N> (random::source &x, const N &n, maybe<unsigned> rounds) {
        unsigned actual_rounds = bool (rounds) ? *rounds : DefaultMillerRabinTrials;

        // NOTE on windows it's possible that rounds could be too big to fit in a long,
        // but that would not be a realistic value for this algorithm, as you only need
        // about 64 even for cryptographic applications.
        if constexpr (sizeof (long) <= sizeof (unsigned) && numeric_limits<long>::max () < actual_rounds) {
            throw exception {} << "number of rounds is too big to work with NTL.";
        }

        if (NTL::random_function (
            x,
            static_cast<long (*) (const NTL::ZZ &, long)> (NTL::ProbPrime),
            n.Value,
            static_cast<long> (actual_rounds))) return prime<N> (n, probable);
        else return prime<N> {};
    }

    template <> prime<N> inline generate_random_prime<N> (random::source &x, uint32 bits, generate_prime_parameters params) {

        unsigned actual_rounds = bool (params.Rounds) ? *params.Rounds : DefaultMillerRabinTrials;

        // NOTE on windows it's possible that rounds could be too big to fit in a long,
        // but that would not be a realistic value for this algorithm, as you only need
        // about 64 even for cryptographic applications.
        if constexpr (sizeof (long) <= sizeof (unsigned) && numeric_limits<long>::max () < actual_rounds) {
            throw exception {} << "number of rounds is too big to work with NTL.";
        }

        if (params.Safe) return prime<N> {N {NTL::random_function (
                x, NTL::GenGermainPrime_ZZ,
                static_cast<long> (bits) - 1u,
                static_cast<long> (actual_rounds))} * 2u + 1u, probable};
        else return prime<N> {N {NTL::random_function (
            x, NTL::GenPrime_ZZ,
            static_cast<long> (bits),
            static_cast<long> (actual_rounds)
        )}, probable};
    }

    template <Number NN> prime<NN> inline is_prime (random::source &x, const NN &n, maybe<unsigned> rounds) {
        auto p = is_prime<N> (x, convert<N> (n), rounds);
        if (bool (p)) return prime<NN> {convert<NN> (p.Value), probable};
        return {};
    }

    template <Number NN> prime<NN> inline generate_random_prime (random::source &x, uint32 bits, generate_prime_parameters p) {
        return prime<NN> (generate_random_prime<N> (x, bits, p));
    }

}

