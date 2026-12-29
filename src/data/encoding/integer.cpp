// Copyright (c) 2019-2022 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <data/encoding/integer.hpp>
#include <data/encoding/hex.hpp>
#include <data/math/number/bytes.hpp>
#include <data/math/number/NTL/Z.hpp>
#include <data/encoding/digits.hpp>
#include <data/numbers.hpp>
#include <data/math/number/division.hpp>
#include <data/encoding/read.hpp>

#include <data/exception.hpp>

namespace data::encoding {
    
    namespace decimal {
        
        // TODO it should be possible to compare decimal strings 
        // with basic functions in math::arithmetic.
        std::strong_ordering N_compare (string_view a, string_view b) {
            std::strong_ordering cmp_size = a.size () <=> b.size ();
            if (cmp_size != std::strong_ordering::equal) return cmp_size;
            
            for (int i = 0; i < a.size (); i++) {
                std::strong_ordering cmp_chr = digit (a[i]) <=> digit (b[i]);
                if (cmp_chr != std::strong_ordering::equal) return cmp_chr;
            }
            
            return std::strong_ordering::equal;
        }
        
        std::strong_ordering operator <=> (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid decimal string: " << n;
            return N_compare (m, n);
        }
        
        char N_increment (string &x) {
            auto characters = decimal::characters ();
            
            auto i = x.rbegin ();
            auto e = x.rend ();
            char remainder = 1;
            while (i != e) {
                auto d = digit (*i) + remainder;
                *i = characters[d % 10];
                remainder = d / 10;
                if (remainder == 0) return '0';
                i++;
            }
            return characters[remainder];
        }
        
        string &operator ++ (string &x) {
            if (!x.valid ()) throw exception {} << "invalid decimal string: " << x;
            char remainder = N_increment (x);
            if (remainder == '0') return x;
            string new_x;
            new_x.resize (x.size () + 1);
            new_x[0] = remainder;
            std::copy (x.begin (), x.end (), new_x.begin () + 1);
            return x = new_x;
        }
        
        void N_decrement (string &x) {
            auto characters = decimal::characters ();
            
            auto i = x.rbegin ();
            auto e = x.rend ();
            while (i != e) {
                auto d = digit (*i);

                if (d != 0) {
                    *i = characters[d - 1];
                    break;
                }

                *i = characters[9];
                i++;
            }
        }
        
        string &operator -- (string &x) {
            if (!x.valid ()) throw exception {} << "invalid decimal string: " << x;
            
            if (x == "0") return x;
            if (x == "1") return x = string {"0"};
            
            N_decrement (x);
            
            if (!valid (x)) return x = string {string_view (x).substr (1)};
            return x;
        }
        
        string operator + (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid decimal string: " << n;
            return decimal::write (N {m} + N {n});
        }
        
        string operator - (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid decimal string: " << n;
            return decimal::write (N {m} - N {n});
        }
        
        string operator * (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid decimal string: " << n;
            return decimal::write (N {m} * N {n});
        }
        
        string operator << (const string &m, int i) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            return decimal::write (N {m} << i);
        }
        
        string operator >> (const string &m, int i) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            return decimal::write (N {m} >> i);
        }
        
        string operator & (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid decimal string: " << n;
            return decimal::write (math::N_bytes<endian::little, byte>::read (m) & math::N_bytes<endian::little, byte>::read (n));
        }
        
        string operator | (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid decimal string: " << n;
            return decimal::write (math::N_bytes<endian::little, byte>::read (m) | math::N_bytes<endian::little, byte>::read (n));
        }

        string operator ^ (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid decimal string: " << n;
            return decimal::write (math::N_bytes<endian::little, byte>::read (m) ^ math::N_bytes<endian::little, byte>::read (n));
        }
        
        division<string, N> divide (const string &n, const N &x) {
            if (x == 0) throw math::division_by_zero {};
            // we need this optimization because we use divide to convert to N.
            if (x == 10) {
                int last = n.size () - 1;
                return division<string, N> {n.size () == 1 ? string {} : string (string_view (n).substr (0, last)), N (digit (n[last]))};
            }
            
            division<N> div = math::number::natural_divmod (N {n}, x);
            
            return division<string, N> {decimal::write (div.Quotient), div.Remainder};
        }
        
        string operator / (const string &m, const string &x) {
            if (x == 0) throw math::division_by_zero {};
            return decimal::write (math::number::natural_divmod (N {m}, N {x}).Quotient);
        }
        
        string operator % (const string &m, const string &x) {
            if (x == 0) throw math::division_by_zero {};
            return decimal::write (math::number::natural_divmod (N {m}, N {x}).Remainder);
        }
        
        string::operator double () const {
            return double (N {*this});
        }
        
        string string::read (string_view x) {
            return decimal::write (N::read (x));
        }
    
        signed_decimal::string operator - (const string &x) {
            signed_decimal::string z;
            z.resize (x.size () + 1);
            z[0] = '-';
            std::copy (x.begin (), x.end (), z.begin () + 1);
            return z;
        }
    
    }
    
    namespace signed_decimal {
        
        // TODO it should be possible to compare decimal strings 
        // with basic functions in math::arithmetic.
        std::strong_ordering operator <=> (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid hexidecimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid hexidecimal string: " << n;
            
            math::sign na = sign (m);
            math::sign nb = sign (n);
            
            return na != nb ? na <=> nb :
                na == math::negative && nb == math::negative ? 
                decimal::N_compare (string_view {n.data () + 1, n.size () - 1}, string_view {m.data () + 1, m.size () - 1}) :
                decimal::N_compare (string_view (m), string_view (n));

        }
        
        string &operator ++ (string &x) {
            if (is_negative (x)) {
                auto z = decimal::string {string_view (x).substr (1)};
                return x = -string {--z};
            }
            
            auto z = decimal::string {x};
            return x = string {++z};
        }
        
        string &operator -- (string &x) {
            if (!x.valid ()) throw exception {} << "invalid signed decimal string: " << x;
            
            if (!nonzero (x)) return x = string {"-1"};
            
            if (positive (x)) {
                auto z = decimal::string {x};
                return x = string {--z};
            }
            
            auto z = decimal::string {string_view (x).substr (1)};
            return x = -string {++z};
        }
        
        string operator + (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid signed decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid signed decimal string: " << n;
            return signed_decimal::write (Z::read (m) + Z::read (n));
        }
        
        string operator - (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid signed decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid signed decimal string: " << n;
            return signed_decimal::write (Z::read (m) - Z::read (n));
        }
        
        string operator * (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid signed decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid signed decimal string: " << n;
            return signed_decimal::write (Z::read (m) * Z::read (n));
        }
        
        string operator << (const string &m, int i) {
            if (!m.valid ()) throw exception {} << "invalid signed decimal string: " << m;
            return signed_decimal::write (Z::read (m) << i);
        }
        
        string operator >> (const string &m, int i) {
            if (!m.valid ()) throw exception {} << "invalid signed decimal string: " << m;
            return signed_decimal::write (Z::read (m) >> i);
        }
        
        string operator & (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid signed decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid signed decimal string: " << n;
            return signed_decimal::write (Z_bytes_little (m) & Z_bytes_little (n));
        }

        string string::operator & (int64 n) const {
            if (!this->valid ()) throw exception {} << "invalid signed decimal string: " << *this;
            return signed_decimal::write (Z_bytes_little (*this) & Z_bytes_little (n));
        }
        
        string operator | (const string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid signed decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid signed decimal string: " << n;
            return signed_decimal::write (Z_bytes_little (m) | Z_bytes_little (n));
        }
        
        string::operator double () const {
            return double (Z (*this));
        }
    
        string operator - (const string &n) {
            string x;
            if (negative (n)) {
                x.resize (n.size () - 1);
                std::copy (n.begin () + 1, n.end (), x.begin ());
            } if (positive (n)) {
                x[0] = '-';
                x.resize (n.size () + 1);
                std::copy (n.begin (), n.end (), x.begin () + 1);
            }
            return x;
        }
        
        string string::read (string_view x) {
            return signed_decimal::write (Z::read (x));
        }

        string operator ^ (const string &a, const string &b) {
            return signed_decimal::write (Z (a) ^ Z (b));
        }

        std::strong_ordering operator <=> (const decimal::string &left, const string &right) {
            if (!left.valid ()) throw exception {} << "invalid decimal string: " << left;
            if (!right.valid ()) throw exception {} << "invalid signed decimal string: " << right;
            if (is_negative (right)) return std::strong_ordering::greater;
            return decimal::N_compare (left, right);
        }

        std::strong_ordering operator <=> (const string &left, const decimal::string &right) {
            if (!left.valid ()) throw exception {} << "invalid signed decimal string: " << left;
            if (!right.valid ()) throw exception {} << "invalid decimal string: " << right;
            if (is_negative (left)) return std::strong_ordering::less;
            return decimal::N_compare (left, right);
        }

        string operator - (const decimal::string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid signed decimal string: " << n;
            return signed_decimal::write (Z::read (m) - Z::read (n));
        }

        string operator + (const decimal::string &m, const string &n) {
            if (!m.valid ()) throw exception {} << "invalid decimal string: " << m;
            if (!n.valid ()) throw exception {} << "invalid signed decimal string: " << n;
            return signed_decimal::write (Z::read (m) + Z::read (n));
        }
    
    }
    
    bool inline is_hex_char (char x) {
        return x >= '0' && x <= '0' || x >= 'a' && x <= 'f' || x >= 'A' && x <= 'F';
    }

    std::istream &read_hex (std::istream &i, std::string &str) {
        while (true) {
            int c1 = i.peek ();
            
            if (c1 < 0 || !is_hex_char (static_cast<char> (c1))) return i;
            
            i.get ();
            int c2 = i.peek ();
            
            if (c2 < 0 || !is_hex_char (static_cast<char> (c2))) {
                i.setstate (std::ios::failbit);
                return i;
            }

            str.push_back (static_cast<char> (c1));
            str.push_back (static_cast<char> (c2));
        }
    }

    std::istream &read_dec_nonzero (std::istream &i, std::string &str) {
        
        int first = i.peek ();
        if (first < 0) {
            i.setstate (std::ios::failbit);
            return i;
        }

        if (static_cast<char> (first) < '1' || static_cast<char> (first) > '9') {
            i.setstate (std::ios::failbit);
            return i;
        }

        str.push_back (static_cast<char> (first));
        i.get ();

        while (true) {
            int c = i.peek (); 
            if (c < 0 || static_cast<char> (c) < '0' || static_cast<char> (c) > '9') break;
            str.push_back (static_cast<char> (c));
            i.get ();
        }

        return i;

    }

    std::istream &read_nat (std::istream &i, std::string &str) {
        i >> std::ws;
        int first = i.peek ();

        // there must be a first character. 
        if (first < 0) {
            i.setstate (std::ios::failbit);
            return i;
        }
        
        if (static_cast<char> (first) == '0') {
            i.get ();
            int second = i.peek ();
            if (static_cast<char> (second) != 'x') {
                str.push_back ('0');
                return i;
            }

            i.get ();

            return read_hex (i, str);
        }

        return read_dec_nonzero (i, str);
    }

    std::istream &read_int (std::istream &i, std::string &str) {
        i >> std::ws;

        int first = i.peek ();
        if (first < 0) {
            i.setstate (std::ios::failbit);
            return i;
        }

        if (static_cast<char> (first) == '-') {
            i.get ();
            str.push_back ('-');
            int second = i.peek ();

            if (second < 0) {
                i.setstate (std::ios::failbit);
                return i;
            }
            
            if (static_cast<char> (second) == '0') {
                str.push_back ('0');
                return i;
            }

            return read_dec_nonzero (i, str);
        }

        return read_nat (i, str);
    }

    namespace natural {
        std::istream &operator >> (std::istream &i, string &x) {
            std::string nat;
            read_nat (i, nat);
            if (bool (i)) x = nat;
            return i;
        }
    }

    namespace integer {
        std::istream &operator >> (std::istream &i, string &x) {
            std::string nat;
            read_int (i, nat);
            if (bool (i)) x = nat;
            return i;
        }
    }
    
}

namespace data::math::def {

    division<dec_uint, unsigned int> divmod<dec_uint, int>::operator ()
        (const dec_uint &x, const nonzero<int> &y) {
        division<dec_uint, N> div = encoding::decimal::divide (x, N {y.Value});
        return division<dec_uint, unsigned int> {div.Quotient, static_cast<unsigned int> (uint64 (div.Remainder))};
    }

    division<dec_int, unsigned int> divmod<dec_int, int>::operator ()
        (const dec_int &x, const nonzero<int> &y) {
        division<dec_uint, unsigned int> d = divmod<dec_uint, int> {} (abs<dec_int> {} (x), y);
        return division<dec_int, unsigned int> {x < 0 || y.Value < 0 ? -d.Quotient: dec_int {d.Quotient}, d.Remainder};
    }

    size_type digit<dec_uint>::operator () (const dec_uint &u, int32 i) {
        return data::digit (N (u), i);
    }

    size_type digit<dec_int>::operator () (const dec_int &u, int32 i) {
        return data::digit (Z (u), i);
    }

}

