// Copyright (c) 2019-202[ Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <span>
#include <data/types.hpp>
#include <data/exception.hpp>

namespace data::meta {

    template <uint32 X, uint32 ceil>
    struct ceiling {
        constexpr static uint32 value = (X % ceil == 0 ? X : X % ceil);
    };
    
}

namespace data {
    
    // Slice is an indexed section of an array which
    // can create smaller slices. 
    template <typename X, size_type ...> struct slice;

    using byte_slice = slice<const byte>;
    
    // Slice is an indexed section of an array which
    // can create smaller slices. 
    template <typename X> struct slice<X> : std::span<X> {
        using std::span<X>::span;
        
        constexpr X &operator [] (size_type i) const {
            if (this->size () == 0) throw out_of_range {"slice size 0"};
            if (i < 0 || i >= this->size ()) return this->operator [] ((i + this->size ()) % this->size ());
            return this->data ()[i];
        }
        
        constexpr bool operator == (const slice<X> s) const {
            if (this->data () == s.data ()) return true;
            if (this->size () != s.size ()) return false;
            for (int i = 0; i < this->size (); i++)
                if (operator [] (i) != s[i])
                    return false;
            return true;
        }

        /// Selects a range from the current slice
        /// \param b range begins from this index inclusive
        /// \param e range ends at this index excluisive
        /// \return a slice containing the requested range
        [[nodiscard]] slice<X> range (int begin, int end) const {
            if (end < 0) end = this->size () + end;
            if (begin >= end || begin >= this->size () || end > this->size ()) return slice {};
            return slice {this->data () + begin, this->data () + end};
        }

        /// Selects a range from the current slice up to end of slice
        /// \param b  range begins from this index inclusive
        /// \return a slice containing the requested range
        [[nodiscard]] slice<X> range (int32 b) const {
            return range (0, b);
        }

        template <size_type b, size_type e>
        slice<X, e - b> range () const {
            return slice<X, e - b> {this->data () + b, e - b};
        }

        slice<X> drop (size_type b) const {
            return range (b, this->size ());
        }

        slice<X> take (size_type b) const {
            return range (0, b);
        }

    };
    
    template <typename X, size_type n> struct slice<X, n> : public std::span<X, n> {
        //constexpr const static size_type size = n;

        using std::span<X, n>::span;
        slice (X *x): std::span<X, n> {x, n} {}

        constexpr X &operator [] (size_type i) const {
            if (this->size () == 0) throw out_of_range {"slice size 0"};
            if (i < 0 || i >= this->size ()) return this->operator [] ((i + this->size ()) % this->size ());
            return this->data ()[i];
        }

        bool operator == (const slice<X, n> s) const {
            if (this->data () == s.data ()) return true;
            if (this->size () != s.size ()) return false;
            for (int i = 0; i < this->size (); i++)
                if (operator [] (i) != s[i])
                    return false;
            return true;
        }

        operator slice<X> () const {
            return slice<X> {this->data (), this->data () + n};
        }

        template <size_type b, size_type e> slice<X, e - b> range () const {
            return slice<X, e - b> {this->data () + b, e - b};
        }

    };

}
