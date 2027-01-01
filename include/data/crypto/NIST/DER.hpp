#include <data/numbers.hpp>

namespace data::crypto {

    // DER is a serialization format that does not refer to
    // any particular cryptosystem.
    struct DER {
        Z_bytes_big R;
        Z_bytes_big S;

        DER ();
        DER (const Z_bytes_big &, const Z_bytes_big &);

        size_type serialized_size () {
            return R.size () + S.size () + 6;
        }

        bool valid () const;
    };

    writer<byte> &operator << (writer<byte> &, const DER &);
    reader<byte> &operator >> (reader<byte> &, DER &);
}
