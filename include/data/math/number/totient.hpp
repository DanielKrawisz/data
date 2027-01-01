// Copyright (c) 2024 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/fold.hpp>
#include <data/math/number/factor.hpp>

namespace data::math::number {

    template <Number N> nonzero<N> inline totient (nonzero<N> n, eratosthenes<N> &e) {
        std::cout << "call totient on " << n << std::endl;
        return nonzero<N> (fold ([] (const N &n, const power<prime<N>, N> &p) -> N {
            return n * data::pow<N, N> (p.Base.Value, p.Exponent - 1u) * (p.Base.Value - 1u);
        }, N (1), factorize<N> (n, e)));
    }

    template <Number N> nonzero<N> inline totient (prime<N> p, eratosthenes<N> &e) {
        return nonzero<N> (p.Value - 1);
    }

}
