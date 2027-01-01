// Copyright (c) 2019-2021 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <data/encoding/base64.hpp>
#include <data/string.hpp>

namespace data::encoding::base64 {
    
    size_type size (string_view source) {
        size_type source_size = source.size ();

        if (source_size < 4) return 0;

        if (source[source_size - 1] == '=') {
            if (source[source_size - 2] == '=') return ((source_size - 4) / 4) * 3 + 1;
            else return ((source_size - 4) / 4) * 3 + 2;
        }

        return (source_size / 4) * 3;
    }
    
    uint32 padding (string_view source) {
        size_type source_size = source.size ();

        if (source_size < 4) return 0;

        if (source[source_size - 1] == '=') {
            if (source[source_size - 2] == '=') return 2;
            else return 1;
        }

        return 0;
    }
    
    maybe<bytes> read (string_view source) {
        if (!base64::valid (source)) return {};
        
        const static uint32_t mask = 0x000000FF;
        
        std::vector<byte> b {};

        b.reserve (((source.length () / 4) * 3) - base64::padding (source));

        uint32_t value = 0;
        for (auto cursor = source.begin (); cursor < source.end ();) {
            for (size_type position = 0; position < 4; position++) {
                value <<= 6;
                if (*cursor >= 0x41 && *cursor <= 0x5A)
                    value |= *cursor - 0x41;
                else if (*cursor >= 0x61 && *cursor <= 0x7A)
                    value |= *cursor - 0x47;
                else if (*cursor >= 0x30 && *cursor <= 0x39)
                    value |= *cursor + 0x04;
                else if (*cursor == 0x2B)
                    value |= 0x3E;
                else if (*cursor == 0x2F)
                    value |= 0x3F;
                else if (*cursor == Pad) {
                    // Handle 1 or 2 pad characters.
                    switch (source.end () - cursor) {
                        case 1:
                            b.push_back ((value >> 16) & mask);
                            b.push_back ((value >> 8) & mask);
                            return bytes (std::move (b));
                        case 2:
                            b.push_back ((value >> 10) & mask);
                            return bytes (std::move (b));
                        default:
                            return {};
                    }
                } else return {};

                cursor++;
            }

            b.push_back ((value >> 16) & mask);
            b.push_back ((value >> 8) & mask);
            b.push_back ((value >> 0) & mask);
        }

        return bytes {std::move (b)};
    }
    
    string write (byte_slice sourceBytes) {
        std::string output;
        const auto size = sourceBytes.size ();
        output.reserve (((size / 3) + (size % 3 > 0)) * 4);
        
        std::string Characters = characters ();

        uint32_t value;
        auto cursor = sourceBytes.begin ();
        for (size_type position = 0; position < size / 3; position++)
        {
            // Convert to big endian.
            value = (*cursor++) << 16;

            value += (*cursor++) << 8;
            value += (*cursor++);
            output.append (1, Characters[(value & 0x00FC0000) >> 18]);
            output.append (1, Characters[(value & 0x0003F000) >> 12]);
            output.append (1, Characters[(value & 0x00000FC0) >> 6]);
            output.append (1, Characters[(value & 0x0000003F) >> 0]);
        }

        switch (size % 3)
        {
            case 1:
                // Convert to big endian.
                value = (*cursor++) << 16;

                output.append (1, Characters[(value & 0x00FC0000) >> 18]);
                output.append (1, Characters[(value & 0x0003F000) >> 12]);
                output.append (2, Pad);
                break;
            case 2:
                // Convert to big endian.
                value = (*cursor++) << 16;

                value += (*cursor++) << 8;
                output.append (1, Characters[(value & 0x00FC0000) >> 18]);
                output.append (1, Characters[(value & 0x0003F000) >> 12]);
                output.append (1, Characters[(value & 0x00000FC0) >> 6]);
                output.append (1, Pad);
                break;
        }

        return {output};
    }
    
    string write (uint64 x) {
        return write (byte_slice {uint64_big (x).data (), sizeof (uint64)});
    }
    
    string write (uint32 x) {
        return write (byte_slice {uint32_big (x).data (), sizeof (uint32)});
    }
    
    string write (uint16 x) {
        return write (byte_slice {uint16_big (x).data (), sizeof (uint16)});
    }
    
    string write (byte x) {
        return write (byte_slice {(byte*) (&x), sizeof (byte)});
    }
}
