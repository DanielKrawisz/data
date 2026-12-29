#include <iomanip>
#include <data/string.hpp>
#include <data/stream.hpp>
#include <data/encoding/read.hpp>

namespace data {

    std::ostream &operator << (std::ostream &o, const string &x) {
        return o << "\"" << static_cast<std::string> (x) << "\"";
    }

    std::istream &operator >> (std::istream &i, string &x) {
        i >> std::ws;
        int first = i.peek ();
        
        if (first < 0 || static_cast<char> (first) != '"') {
            i.setstate (std::ios::failbit);
            return i;
        }
        
        return i >> std::quoted (x);
    }

    string::operator bytes () const {
        std::vector<byte> b (this->size ());
        std::copy (begin (), end (), b.data ());
        return bytes (std::move (b));
    }

    template <typename X>
    void inline write_to_stream (std::ostream &o, X x) {
        o << x;
    }

    template <typename X, typename Y, typename ... P>
    void inline write_to_stream (std::ostream &o, X x, Y y, P ... p) {
        write_to_stream (o, x);
        write_to_stream (o, y, p...);
    }

    template <typename X, typename ... P>
    std::string write_error_string (X x, P... p) {
        std::stringstream ss;
        write_to_stream (ss, x, p...);
        return ss.str ();
    }

    string substring (const std::string &x, int64 begin, int64 end) {
        size_type size = x.size ();
        size_type positive_begin;
        size_type positive_end;

        if (begin < 0) {
            int back_begin = static_cast<int> (size) + begin;
            if (back_begin < 0) throw out_of_range
                {write_error_string ("reading ", begin, " from the end of a string of size ", size)};
            else positive_begin = static_cast<size_type> (back_begin);
        } else if (begin > size) throw out_of_range
            {write_error_string ("reading ", begin, " from a string of size ", size)};
        else positive_begin = static_cast<size_type> (begin);

        if (end < 0) {
            int back_end = static_cast<int> (size) + end;
            if (back_end < 0) throw out_of_range
                {write_error_string ("reading ", end, " from the end of a string of size ", size)};
            else positive_end = static_cast<size_type> (back_end);
        } else if (end > size) throw out_of_range
            {write_error_string ("reading ", end, " from a string of size ", size)};
        else positive_end = static_cast<size_type> (end);

        if (positive_begin > positive_end) throw out_of_range
            {write_error_string ("attempt to read a string backwards from ", begin, " to ", end)};

        return x.substr (positive_begin, positive_end);
    }

    stack<string_view> split (string_view s, string_view delimiter) {
        stack<string_view> pieces;

        size_type begin_pos = 0;
        size_type end_pos;
        while ((end_pos = s.find (delimiter, begin_pos)) != string::npos) {
            pieces = pieces >> string_view {s.data () + begin_pos, end_pos - begin_pos};
            begin_pos = end_pos + delimiter.length ();
        }

        return reverse (pieces >> string_view {s.data () + begin_pos, s.size () - begin_pos});
    }

}

