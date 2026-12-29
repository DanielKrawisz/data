// Copyright (c) 2019-2025 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/sequence.hpp>
#include <data/slice.hpp>
#include <data/valid.hpp>

namespace data {
    
    // Cross (for cross product) is an iterable fixed-size container of any size.
    // Cross resembles a vector with the ability to resize removed.
    // Other improvements include: being able to index from the end with
    // negative numbers as well as from the beginning.
    template <std::default_initializable X> struct cross;

    template <std::equality_comparable X> bool operator == (const cross<X> &, const cross<X> &);

    template <typename X> cross<X> operator * (const cross<X> &, const cross<X> &);

    template <std::default_initializable X> struct cross : protected std::vector<wrapped<X>> {

        using vector = std::vector<wrapped<X>>;
        using value_type = X;
        using vector::size_type;

        cross () = default;

        // make an empty cross with a certain reserved capacity.
        static cross reserve (data::size_type capacity) {
            vector v {};
            v.reserve (capacity);
            return cross (std::move (v));
        }

        cross (vector &&v) : vector {v} {}

        cross (const cross &) = default;
        cross (cross &&) = default;
        cross &operator = (const cross &) = default;
        cross &operator = (cross &&) = default;

        explicit cross (data::size_type size, const X &fill);
        explicit cross (data::size_type size, function<X (data::size_type)>);
        explicit cross (data::size_type begin, data::size_type end, function<X (data::size_type)>);
        explicit cross (data::size_type begin, data::size_type end, data::size_type interval, function<X (data::size_type)>);
        
        cross (std::initializer_list<X> x);

        // construct from a sequence or iterable type whose value
        // can be converted to X.
        template<class list>
        requires (Sequence<list> && ImplicitlyConvertible<first_return_type<list>, X>) ||
            (ConstIterable<list> && ImplicitlyConvertible<decltype (*std::begin(std::declval<const list &> ())), X>)
        static cross from (const list &l);

        template<class F, class list> requires (Sequence<list> &&
            std::invocable<F&, first_return_type<list>> &&
            ImplicitlyConvertible<std::invoke_result_t<F&, first_return_type<list>>, X>) ||
            (ConstIterable<list> &&
            std::invocable<F&, decltype(*std::begin(std::declval<const list&>()))> &&
            ImplicitlyConvertible<std::invoke_result_t<F&, decltype(*std::begin(std::declval<const list&>()))>, X>)
        static cross lift (F &&f, const list &l);
        
        bool valid () const;
        
        X &operator [] (data::size_type i);
        
        const X &operator [] (data::size_type i) const;
        
        explicit operator slice<X> ();
        explicit operator slice<const X> () const;
        
        slice<X> range (int);
        slice<X> range (int, int);

        slice<const X> range (int) const;
        slice<const X> range (int, int) const;

        using iterator = vector::iterator;
        using const_iterator = vector::const_iterator;
        using reverse_iterator = vector::reverse_iterator;
        using const_reverse_iterator = vector::const_reverse_iterator;

        using vector::size;
        using vector::data;
        using vector::empty;
        using vector::at;

        using vector::front;
        using vector::back;

        using vector::begin;
        using vector::end;

        using vector::cbegin;
        using vector::cend;

        using vector::rbegin;
        using vector::rend;

        using vector::crbegin;
        using vector::crend;

        using vector::push_back;
        using vector::emplace_back;
        using vector::pop_back;
        using vector::insert;

        const vector &std_vector () const noexcept {
            return *this;
        }

        vector copy_std_vector () const {
            return static_cast<const vector &> (*this);
        }

    protected:

        void fill (const X &x) {
            for (X& z : *this) z = x;
        }
        
    };

    template <std::equality_comparable X> bool operator == (const cross<X> &a, const cross<X> &b) {
        if (a.size () != b.size ()) return false;
        for (int i = 0; i < a.size (); i++) if (a[i] != b[i]) return false;
        return true;
    }
    
    template <typename X>
    cross<X> drop (const cross<X> &x, size_type size) {
        if (size >= x.size ()) return cross<X> {};
        std::vector<X> n (x.size () - size);

        auto i = x.begin () + size;

        for (X &z : n) {
            z = *i;
            i++;
        }

        return cross<X> (std::move (n));
    }

    template <std::default_initializable X>
    std::ostream &operator << (std::ostream &o, const cross<X> &s);

    template <std::default_initializable X>
    X &cross<X>::operator [] (data::size_type i) {
        data::size_type size = this->size ();
        if (size == 0) throw out_of_range {"cross size 0"};
        if (i < 0 || i >= size) return this->operator [] ((i + size) % size);
        return std::vector<X>::operator [] (i);
    }

    template <std::default_initializable X>
    bool cross<X>::valid () const {
        for (const X &x : *this) if (!data::valid (x)) return false;
        return true;
    }

    template <std::default_initializable X>
    const X &cross<X>::operator [] (data::size_type i) const {
        data::size_type size = this->size ();
        if (size == 0) throw out_of_range {"cross size 0"};
        if (i < 0 || i >= size) return this->operator [] ((i + size) % size);
        return std::vector<X>::operator [] (i);
    }

    template <ConstIterable V>
    std::ostream &print_screen_iterable (std::ostream &o, const V &s) {
        auto b = s.begin ();
        o << "[";
        while (true) {
            if (b == s.end ()) return o << "]";
            else if (b != s.begin ()) o << ", ";
            o << *b;
            b++;
        }
    }
    
    template <std::default_initializable X>
    std::ostream inline &operator << (std::ostream &o, const cross<X> &s) {
        return print_screen_iterable (o, s);
    }
    
    template <std::default_initializable X>
    inline cross<X>::cross (data::size_type size, const X &fill) : vector (size, fill) {}
    
    template <std::default_initializable X>
    inline cross<X>::cross (std::initializer_list<X> x) : vector {x} {}
    
    template <std::default_initializable X>
    inline cross<X>::operator slice<X> () {
        return slice<X> (static_cast<std::vector<X> &> (*this));
    }
    
    template <std::default_initializable X>
    inline slice<X> cross<X>::range (int e) {
        return operator slice<X> ().range (e);
    }
    
    template <std::default_initializable X>
    inline slice<X> cross<X>::range (int b, int e) {
        return operator slice<X> ().range (e);
    }

    template <std::default_initializable X>
    cross<X>::cross (data::size_type size, function<X (data::size_type)> f)
        : vector (size)
    {
        for (data::size_type i = 0; i < size; ++i)
            vector::operator[] (i) = f (i);
    }

    template <std::default_initializable X>
    cross<X>::cross (data::size_type begin, data::size_type end, function<X (data::size_type)> f)
        : cross (begin, end, 1, std::move (f)) {}

    template <std::default_initializable X>
    cross<X>::cross (data::size_type begin, data::size_type end, data::size_type interval, function<X (data::size_type)> f)
        : vector ()
    {
        if (interval == 0)
            throw std::invalid_argument ("cross: interval cannot be zero.");

        if (begin >= end)
            return;

        const data::size_type size = 1 + (end - 1 - begin) / interval;

        vector::resize (size);

        for (data::size_type i = 0, j = begin; i < size; ++i, j += interval)
            vector::operator[] (i) = f (j);
    }

    template<std::default_initializable X>
    template<class list>
    requires (Sequence<list> && ImplicitlyConvertible<first_return_type<list>, X>) ||
        (ConstIterable<list> && ImplicitlyConvertible<decltype (*std::begin (std::declval<const list &> ())), X>)
    cross<X> cross<X>::from (const list &l) {
        vector v;

        if constexpr (Sequence<list>) {
            v.reserve (data::size (l));

            auto s = l;
            while (data::size (s) > 0) {
                v.emplace_back (data::first (s));
                s = data::rest (s);
            }

        } else if constexpr (ConstIterable<list>) {
            for (const auto &x : l)
                v.emplace_back (x);
        }

        return cross<X> (std::move (v));
    }

    template<std::default_initializable X>
        template<class F, class list>
        requires (Sequence<list> &&
        std::invocable<F &, first_return_type<list>> &&
        ImplicitlyConvertible<std::invoke_result_t<F &, first_return_type<list>>, X>) ||
        (ConstIterable<list> &&
        std::invocable<F &, decltype (*std::begin(std::declval<const list &>()))> &&
        ImplicitlyConvertible<std::invoke_result_t<F &, decltype (*std::begin (std::declval<const list &> ()))>, X>)
    cross<X> cross<X>::lift (F&& f, const list& l) {

        vector v;

        if constexpr (Sequence<list>) {
            v.reserve (data::size (l));

            auto s = l;
            while (data::size (s) > 0) {
                v.emplace_back (std::invoke (f, first (s)));
                s = rest (s);
            }
        } else if constexpr (ConstIterable<list>) {
            for (const auto &x : l)
                v.emplace_back (std::invoke (f, x));
        }

        return cross { std::move (v) };
    }
    
}
