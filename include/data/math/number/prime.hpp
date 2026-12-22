// Copyright (c) 2019-2023 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/arithmetic.hpp>
#include <data/random.hpp>
#include <iostream> // required by windows.

namespace data::math::number {
    // TODO: this constraint is too narrow
    // because it requires bit operations.
    template <Number N> struct prime;

    template <Number N> struct eratosthenes;
    template <Number N> struct primes;
    template <Number N> struct AKS;

    template <Number N> struct factorization;
    template <Number N> factorization<N> factorize (nonzero<N>, eratosthenes<N> &);

    template <Number N> factorization<N> operator * (const prime<N> &, const prime<N> &);
    template <Number N> factorization<N> operator * (factorization<N>, factorization<N>);

    constexpr const static unsigned DefaultMillerRabinTrials = 64;

    // test primality with Miller-Rabin + trial division.
    template <Number N> prime<N> is_prime (random::source &, const N &, maybe<unsigned> rounds = {});

    // a safe prime is of the form 2 p + 1 where p is also prime.
    template <Number N> prime<N> is_safe (random::source &, const prime<N> &, maybe<unsigned> rounds = {});

    struct generate_prime_parameters {
        maybe<unsigned> Rounds = {};
        bool Safe = false;
    };

    // use miller rabin + trial division, fails with a vanishingly small probability
    template <Number N> prime<N> generate_random_prime (random::source &, uint32 digits, generate_prime_parameters = {});

    // use Maurer’s algorithm. Slower but 100% chance of success.
    template <Number N> prime<N> generate_Maurer (random::source &, uint32 digits);

    template <Number N> prime<N> next_prime (const N &, uint32 trials = DefaultMillerRabinTrials);

    enum likelihood {
        certain,
        probable,
        impossible
    };

    // A number that is known to be prime.
    template <Number N>
    struct prime : nonzero<N> {

        likelihood Likelihood;

        bool valid () const {
            return Likelihood != impossible;
        }

        prime () : nonzero<N> {0u}, Likelihood {impossible} {}

        operator bool () const {
            return valid ();
        }

        // automatic conversions
        template <Number M> requires ImplicitlyConvertible<N, M>
        operator prime<M> () const {
            if (!*this) return {};
            return prime<M> {M (this->Value), Likelihood};
        }

        // explicit conversions
        template <Number M> requires ExplicitlyConvertible<N, M>
        explicit operator prime<M> () const {
            if (!*this) return {};
            return prime<M> {M (this->Value), Likelihood};
        }

    private:
        prime (N p, likelihood l) : nonzero<N> {p}, Likelihood {l} {}

        friend struct eratosthenes<N>;
        friend struct AKS<N>;
        template <Number M> friend struct prime;
        friend factorization<N> factorize<N> (nonzero<N>, eratosthenes<N> &);
        friend prime<N> is_prime<N> (random::source &, const N &, maybe<unsigned> rounds);
        friend prime<N> generate_random_prime<N> (random::source &, uint32 digits, generate_prime_parameters);
        friend prime<N> generate_Maurer<N> (random::source &, uint32 digits);
        friend prime<N> next_prime<N> (const N &, uint32 trials);
    };

    template <Number N>
    std::ostream inline &operator << (std::ostream &o, const prime<N> &p) {
        return o << "prime {" << p.Value << "}";
    }

    template <Number N> prime<N> inline is_safe (random::source &e, const prime<N> &p, maybe<unsigned> rounds) {
        unsigned actual_rounds = bool (rounds) ? *rounds : DefaultMillerRabinTrials;
        return is_prime<N> (e, (p.Value - 1u) / 2u, rounds);
    }

}
