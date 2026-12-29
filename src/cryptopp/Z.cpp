#include <cryptopp/Z.hpp>

namespace CryptoPP {

    Integer import_dec (const dec_int &x) {
        return CryptoPP::Integer {x.c_str ()};
    }

    dec_int export_dec (const Integer &x) {
        return dec_int {CryptoPP::IntToString (x, 10)};
    }

    std::strong_ordering operator <=> (const Z &a, const Z &b) {
        auto c = static_cast<const CryptoPP::Integer &> (a).Compare (b);

        if (c < 0) return std::strong_ordering::less;
        if (c > 0) return std::strong_ordering::greater;
        return std::strong_ordering::equal;
    }

    Z &operator >>= (Z &z, size_type n) {
        if (z.IsNegative ()) {
            Z result = ~z;
            result >>= n;
            z = ~result;
        } else {
            static_cast<Integer &> (z) >>= (n);
        }

        return z;
    }

    Z operator >> (const Z &x, size_type n) {
        if (x.IsNegative ())
            return ~((~x) >> n);

        Z result {x};
        result.CryptoPP::Integer::operator >>= (n);
        return result;
    }

    Z operator & (const Z &a, const Z &b) {
        bool a_is_non_negative = !a.IsNegative ();
        bool b_is_non_negative = !b.IsNegative ();

        if (a_is_non_negative && b_is_non_negative)
            return Z (static_cast<const CryptoPP::Integer &>(a) &
            static_cast<const CryptoPP::Integer &>(b));

        if (!a_is_non_negative && !b_is_non_negative)
            return ~(~a | ~b);

        if (!b_is_non_negative)
            return a - (a & ~b);

        return b - (~a & b);
    }

    Z operator | (const Z &a, const Z &b) {
        bool a_is_non_negative = !a.IsNegative ();
        bool b_is_non_negative = !b.IsNegative ();

        if (a_is_non_negative && b_is_non_negative)
            return Z (static_cast<const CryptoPP::Integer &>(a) |
            static_cast<const CryptoPP::Integer &>(b));

        return ~(~a & ~b);
    }

    Z operator ^ (const Z &a, const Z &b) {
        bool a_is_non_negative = !a.IsNegative ();
        bool b_is_non_negative = !b.IsNegative ();

        if (a_is_non_negative && b_is_non_negative)
            return Z (static_cast<const CryptoPP::Integer &>(a) ^
            static_cast<const CryptoPP::Integer &>(b));

        return (~a & b) | (a & ~b);
    }

}

namespace data::math::def {

    size_type size_in_base<CryptoPP::Z, 2>::operator () (const CryptoPP::Z &x) {
        if (x.IsNegative ())
            return (-x - 1).BitCount () + 1;

        return x.BitCount () + 1;
    }

    CryptoPP::Z pow_mod<CryptoPP::Z, CryptoPP::Z, CryptoPP::Z>::operator () (
        const CryptoPP::Z &x,
        const CryptoPP::Z &y,
        const nonzero<CryptoPP::Z> &m
    ) {
        auto modulus = data::abs (m.Value);

        if (!modulus)
            throw std::domain_error {"zero modulus"};

        auto result = a_exp_b_mod_c (x, y, modulus);

        if (result.IsNegative ())
            result += modulus;

        return CryptoPP::Z {std::move (result)};
    }

    CryptoPP::Z div_2_pow<CryptoPP::Z>::operator() (CryptoPP::Z const &x, uint32 n) {
        CryptoPP::Z result {x};
        result.CryptoPP::Integer::operator >>= (n);
        return result;
    }

}
