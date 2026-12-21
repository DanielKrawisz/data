#include <data/crypto/NIST/DER.hpp>

namespace data::crypto {

    writer<byte> &operator << (writer<byte> &w, const DER &h) {

        Z_bytes_big R {h.R};
        Z_bytes_big S {h.S};

        if (R == 0) R = Z_bytes_big::zero (1);
        if (S == 0) S = Z_bytes_big::zero (1);

        w << byte (0x30);

        w << byte (R.size () + S.size () + 4);

        w << byte (0x02);

        w << byte (R.size ());

        w << R;

        w << byte (0x02);

        w << byte (S.size ());

        w << S;

        return w;

    }

    reader<byte> &operator >> (reader<byte> &r, DER &h) {

        byte v;
        r >> v;
        if (v != byte (0x30)) throw exception {} << "invalid signature format: expected 0x30";

        byte total_size;
        r >> total_size;
        if (total_size < 4) throw exception {} << "invalid signature format: total remaining size too low";

        byte vr;
        r >> vr;
        if (vr != byte (0x02)) throw exception {} << "invalid signature format: expected 0x02 to precede R";

        byte nr;
        r >> nr;

        Z_bytes_big R = read<Z_bytes_big> (r, size_type (nr));

        if (!data::arithmetic::is_minimal<data::negativity::BC> (R.rbegin (), R.rend ()))
            throw exception {} << "invalid signature format: R is not minimally encoded";

        byte vs;
        r >> vs;
        if (vs != byte (0x02)) throw exception {} << "invalid signature format: expected 0x02 to precede S";

        byte ns;
        r >> ns;

        Z_bytes_big S = read<Z_bytes_big> (r, size_type (ns));

        if (!data::arithmetic::is_minimal<data::negativity::BC> (S.rbegin (), S.rend ()))
            throw exception {} << "invalid signature format";

        if (size_type {total_size} != size_type {nr} + size_type {ns} + size_type {4})
            throw exception {} << "invalid signature format";

        h = DER {R, S};

        return r;

    }

}
