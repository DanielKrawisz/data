
// Copyright (c) 2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <cryptopp/rsa.h>
#include <data/exception.hpp>
#include <data/numbers.hpp>
#include <data/math/number/factor.hpp>

// NIST SP 800-56B Rev. 2, Recommendation for Pair-Wise Key-Establishment Using Integer Factorization Cryptography
// RFC 8017 specifies RSAES-OAEP as the encryption scheme to support for new applications. It combines RSA with an encoding procedure that incorporates randomness and a hash function.

// this is bare RSA, so not yet practical in a real system.

namespace data::crypto {

    template <Number num, size_type bits>
    struct RSA {
        using natural = num;

        using message = natural;
        using encrypted = natural;

        struct secret;
        struct pubkey;

        static secret generate (random::source &, const natural &e = 65537);

        static encrypted encrypt (const message &, const pubkey &);
        static message decrypt (const encrypted &, const secret &, random::source &);

        struct pubkey {
            natural N;
            natural E;

            bool operator == (const pubkey &y) const {
                return N == y.N && E == y.E;
            }

            encrypted encrypt (const message &e) const {
                return RSA::encrypt (e, *this);
            }

            friend std::ostream &operator << (std::ostream &o, const pubkey &p) {
                return o << "{" << p.N << ", " << p.E << "}";
            }

        };

        struct secret {
            math::number::prime<natural> P;
            math::number::prime<natural> Q;
            natural D;

            secret (const math::number::prime<natural> &p, const math::number::prime<natural> &q, const natural &d);
            pubkey to_public () const;
            bool valid () const;

            bool operator == (const secret &z) const {
                return P.Value == z.P.Value && Q.Value == z.Q.Value && D == z.D;
            }

            message decrypt (const encrypted &c, random::source &oo) const {
                return RSA::decrypt (c, *this, oo);
            }

            friend std::ostream &operator << (std::ostream &o, const secret &z) {
                return o << "{" << z.P << ", " << z.Q << ", " << z.D << "}";
            }

        private:
            natural DP;
            natural DQ;
            natural Q_;
            friend message RSA::decrypt (const encrypted &, const secret &, random::source &oo);
        };
    };

    template struct RSA<N, 1024>;
    template struct RSA<N, 2048>;
    template struct RSA<N, 3072>;
    template struct RSA<N, 4096>;

    template <Number num, size_type bits> bool RSA<num, bits>::secret::valid () const {
        if (!P.valid () || !Q.valid ()) return false;

        natural n = P.Value * Q.Value;

        // make sure their product as the right size. There is approximately a 3/7 chance that it is too big.
        if constexpr (Natural<num>) {
            if (bit_width (n) != bits) return false;
        } else {
            if (bit_width (n) - 1 != bits) return false;
        }

        natural difference = P.Value > Q.Value ? P.Value - Q.Value : Q.Value - P.Value;

        // make sure their difference is big enough.
        // we allow for toy models that have few bits and are only required
        // to be distinct, rather than to differ by a sufficient amount.
        natural min_difference = 0;

        // NIST recommendation:
        if constexpr (bits > 200) min_difference = natural {1} << (bits / 2 - 100);

        if (difference <= min_difference) return false;

        return bool (invert_mod (D, math::nonzero {LCM (decrement (P.Value), decrement (Q.Value))}));
    }

    template <Number num, size_type bits> RSA<num, bits>::secret RSA<num, bits>::generate (random::source &x, const natural &e) {

        constexpr size_type p_size = (bits + 1) / 2;
        constexpr size_type q_size = bits / 2;

        natural p;
        natural q;

        while (true) {
            // generate two primes
            math::number::prime<natural> p = math::number::generate_random_prime<natural> (x, p_size);
            math::number::prime<natural> q = math::number::generate_random_prime<natural> (x, q_size);

            // make sure their product as the right size. There is approximately a 3/7 chance that it is too big.
            natural n = p.Value * q.Value;

            if constexpr (Natural<num>) {
                if (bit_width (n) != bits) continue;
            } else {
                if (bit_width (n) - 1 != bits) continue;
            }

            natural difference = p > q ? p.Value - q.Value : q.Value - p.Value;

            // make sure their difference is big enough.
            // we allow for toy models that have few bits and are only required
            // to be distinct, rather than to differ by a sufficient amount.,II.', ICJ'.I2.'2.fpffgffgFFFVF'
            natural min_difference = 0;

            // NIST recommendation:
            if constexpr (bits > 200) min_difference = natural {1} << (bits / 2 - 100);

            if (difference <= min_difference) continue;

            natural carmichael = LCM (p.Value - 1, q.Value - 1);

            auto d = invert_mod (e, math::nonzero {carmichael});

            if (d) return secret {p, q, *d};
        }
    }

    template <Number num, size_type bits>
    inline RSA<num, bits>::secret::secret (const math::number::prime<natural> &p, const math::number::prime<natural> &q, const natural &d): P {p}, Q {q}, D {d},
    // there is a problem with these next two lines because of a narrowing conversion warning.
    // if p and q are signed, then subtracting 1u turns them into unsigned.
    DP {mod (d, math::nonzero<natural> {natural (decrement (p.Value))})},
    DQ {mod (d, math::nonzero<natural> {natural (decrement (q.Value))})},
    Q_{*invert_mod (q.Value, p)} {}

    template <Number num, size_type bits>
    RSA<num, bits>::pubkey RSA<num, bits>::secret::to_public () const {

        natural carmichael = LCM (P.Value - 1, Q.Value - 1);

        maybe<natural> e = invert_mod (D, math::nonzero {carmichael});

        if (!e) throw exception {} << "invalid scecret key";

        return pubkey {P.Value * Q.Value, *e};
    }

    template <Number num, size_type bits>
    RSA<num, bits>::encrypted inline RSA<num, bits>::encrypt (const message &m, const pubkey &pk) {
        return pow_mod (m, pk.E, math::nonzero {pk.N});
    }

    // Generic implementation.
    template <Number N>
    N RSA_inverse (
        random::source &source,
        const N &x,
        const N &n,
        const N &e,
        const N &d,
        const N &p,
        const N &q,
        const N &dp,
        const N &dq,
        const N &q_
    ) {
        return math::convert<N> (
            RSA_inverse (
                source,
                math::convert<CryptoPP::Z> (x),
                math::convert<CryptoPP::Z> (n),
                math::convert<CryptoPP::Z> (e),
                math::convert<CryptoPP::Z> (d),
                math::convert<CryptoPP::Z> (p),
                math::convert<CryptoPP::Z> (q),
                math::convert<CryptoPP::Z> (dp),
                math::convert<CryptoPP::Z> (dq),
                math::convert<CryptoPP::Z> (q_)
            )
        );
    }

    template <>
    CryptoPP::Z RSA_inverse<CryptoPP::Z> (
        random::source &source,
        const CryptoPP::Z &x,
        const CryptoPP::Z &n,
        const CryptoPP::Z &e,
        const CryptoPP::Z &d,
        const CryptoPP::Z &p,
        const CryptoPP::Z &q,
        const CryptoPP::Z &dp,
        const CryptoPP::Z &dq,
        const CryptoPP::Z &q_
    ) {

        try {
            CryptoPP::to_crypto_pp_RNG rng {source};

            CryptoPP::InvertibleRSAFunction rsa;

            rsa.Initialize (n, e, d, p, q, dp, dq, q_);

            return CryptoPP::Z {
                rsa.CalculateInverse (rng, x)
            };
        } catch (const CryptoPP::Exception &) {
            return 0;
        }
    }

    // TODO we can use the chinese remainder theorem to optimize this.
    template <Number num, size_type bits>
    RSA<num, bits>::message RSA<num, bits>::decrypt (const encrypted &c, const secret &sk, random::source &source) {
        pubkey p = sk.to_public ();

        return RSA_inverse (source, c, p.N, p.E, sk.D, sk.P.Value, sk.Q.Value, sk.DP, sk.DQ, sk.Q_);
/*
        auto mp = pow_mod (c, sk.DP, sk.P);
        auto mq = pow_mod (c, sk.DQ, sk.Q);

        // this cannot be zero because P and Q are distinct primes.
        return mod (mq + sk.Q.Value * sk.Q_ * (mp - mq), sk.P);
*/

        // the result ought to be the same as this.
        // return pow_mod (c, sk.D, math::nonzero {natural (sk.P * sk.Q)});
    }

}
