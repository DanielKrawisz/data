// Copyright (c) 2026 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/stream.hpp>

namespace data {
    template <typename xof>
    concept XOF =
        std::derived_from<xof, reader<byte>> &&
        requires (byte_slice input) {
            xof {input};
        };
}

namespace data::crypto {
    template <typename kdf>
    concept KDF =
        XOF<kdf> &&
        requires {
            { kdf::strength } -> std::convertible_to<const size_type&>;
        };
}


