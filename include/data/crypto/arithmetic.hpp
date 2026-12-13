// Copyright (c) 2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <data/numbers.hpp>
#include <data/math/algebra/finite_field.hpp>

namespace data::crypto {

    template<Number Z>
    Z pow_mod (const Z &base, const Z &exp, const Z &mod) {

        if constexpr (!std::same_as<Z, OpenSSL::Z>) {

            return math::convert<Z> (
                pow_mod<OpenSSL::Z> (
                    math::convert<OpenSSL::Z> (base),
                    math::convert<OpenSSL::Z> (exp),
                    math::convert<OpenSSL::Z> (mod)
                )
            );

        } else {

            if (BN_is_zero (mod.Value))
                throw exception{} << "Zero modulus.";

            if (BN_is_negative (exp.Value))
                throw exception{} << "Negative exponent.";

            OpenSSL::Z modulus {BN_dup (mod.Value)};
            OpenSSL::Z normalized_base {BN_new ()};
            OpenSSL::Z result {BN_new ()};

            if (!modulus.Value || !normalized_base.Value || !result.Value)
                throw exception{} << "OpenSSL allocation failure.";

            // The modulus must be positive and odd.
            BN_set_negative (modulus.Value, 0);

            if (!BN_is_odd (modulus.Value))
                throw exception{} << "Modulus must be odd.";

            auto ctx = std::unique_ptr<BN_CTX, decltype(&BN_CTX_free)> {
                BN_CTX_new (), BN_CTX_free
            };

            if (!ctx)
                throw exception{} << "BN_CTX allocation failure.";

            // Normalize the base into the range [0, modulus).
            if (BN_nnmod (
                normalized_base.Value,
                base.Value,
                modulus.Value,
                ctx.get ()
            ) != 1)
                throw exception{} << "BN_nnmod failed.";

                if (BN_mod_exp_mont_consttime (
                    result.Value,
                    normalized_base.Value,
                    exp.Value,
                    modulus.Value,
                    ctx.get (),
                                               nullptr
                ) != 1)
                    throw exception{} << "BN_mod_exp_mont_consttime failed.";

                    return result;
        }
    }

    template <auto P, Number Exp> math::number::modular<P, Exp> inline pow (const math::number::modular<P, Exp> &m, const Exp &e) {
        return pow_mod (m.Value, e, math::number::modular<P, Exp>::modulus ());
    }

    template <auto P, Number Exp> requires Same<decltype (P), Exp> math::prime_field<P> inline pow (const math::prime_field<P> &m, const Exp &e) {
        return pow_mod (m.Value, e, math::number::modular<P, Exp>::modulus ());
    }

}
