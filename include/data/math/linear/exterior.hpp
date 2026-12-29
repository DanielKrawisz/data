
// Copyright (c) 2025 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/tuple.hpp>
#include <data/math/linear/matrix.hpp>
#include <data/math/field.hpp>
#include <data/math/combinatorics.hpp>

namespace data::math {

    // the exterior algebra comprises scalars, vectors, asymmetric 2-tensors, etc.
    template <Ring X, size_type dim, size_type order> requires (order <= dim) struct exterior;

    // negate
    template <Ring X, size_type dim, size_type u>
    exterior<X, dim, u> operator - (const exterior<X, dim, u> &);

    // scalar multiplication
    template <Ring X, size_type dim, size_type u>
    exterior<X, dim, u> operator * (const exterior<X, dim, u> &, const X &);

    template <Ring X, size_type dim, size_type u>
    exterior<X, dim, u> operator * (const X &, const exterior<X, dim, u> &);

    // addition
    template <Ring X, size_type dim, size_type u>
    exterior<X, dim, u> operator + (const exterior<X, dim, u> &, const exterior<X, dim, u> &);

    template <Ring X, size_type dim, size_type u>
    exterior<X, dim, u> operator - (const exterior<X, dim, u> &, const exterior<X, dim, u> &);

    // exterior product
    template <Ring X, size_type dim, size_type A, size_type B> requires (A + B <= dim)
    exterior<X, dim, A + B> operator ^ (const exterior<X, dim, A> &, const exterior<X, dim, B> &);

    // Hodge star
    template <Ring X, size_type dim, size_type order>
    requires requires (const X &x, const X &y) {
        {x * inner (x, y)};
    } exterior<X, dim, dim - order> operator * (const exterior<X, dim, order> &);

    template <Ring X, size_type dim, size_type order>
    X contract (const exterior<X, dim, order> &, const exterior<X, dim, dim - order> &);

    // generate a matrix that projects onto the subspace defined by the exterior object.
    // the second exterior object is left unchanged.
    template <Field X, size_type dim, size_type order>
    matrix<X, dim, dim> projector (const exterior<X, dim, order> &a, const exterior<X, dim, dim - order> &b);

    template <Field X, size_type dim, size_type order>
    exterior<X, dim, order> antisymetrize (tensor<X, dim, order>);

    template <Ring X, size_type dim, size_type order>
    requires requires (std::ostream &o, const X &x) {
        { o << x };
    } std::ostream &operator << (std::ostream &o, const exterior<X, dim, order> &x);
}

namespace data::math::def {
    // this turns exterior objects into additive groups.
    template <Ring X, size_type dim, size_type order>
    struct inverse<plus<exterior<X, dim, order>>, exterior<X, dim, order>> {
        exterior<X, dim, order> operator () (const exterior<X, dim, order> &a, const exterior<X, dim, order> &b) const {
            return b - a;
        }
    };

    // this means that an inner product is automatically defined on exterior objects.
    template <Ring X, size_type dim, size_type order>
    struct conjugate<exterior<X, dim, order>> {
        exterior<X, dim, dim - order> operator () (const exterior<X, dim, order> &x) const {
            return *x;
        }
    };
}

namespace data::math {

    // TODO an exterior<x, dim, order> object should extend symmetric_tensor<X, dim + order - 1, order>.
    template <Ring X, size_type dim, size_type order> requires (order <= dim) struct symmetric_tensor;

    // specialization for scalar type.
    template <Ring X, size_type dim> struct exterior<X, dim, 0> : array<X> {
        using array<X>::array;
        exterior (const array<X> &x) : array<X> {x} {}
        exterior (array<X> &&x): array<X> {x} {}
    };

    // specialization for vector type.
    template <Ring X, size_type dim> struct exterior<X, dim, 1> : array<X, dim> {
        using array<X, dim>::array;
        exterior (const array<X, dim> &x) : array<X, dim> {x} {}
        exterior (array<X, dim> &&x): array<X, dim> {x} {}
    };

    namespace {
        template<class X, size_type dim, size_type order, size_type... Is>
        auto make_exterior_tuple (std::index_sequence<Is...>) ->
            std::tuple<exterior<X, dim - Is - 1, order - 1>...>;

        template <Ring X, size_type dim, size_type order> struct exterior_parent {
            using type = decltype (make_exterior_tuple<X, dim, order> (std::make_index_sequence<dim - order + 1> {}));
        };

        // An exterior object of dimension d and order n has an element for every
        // permutation of every subset of the numbers 0 ... d - 1. However, elements
        // for permutations of the same subset are the same except that they may
        // differ by a sign. We save space by storing only one element for each
        // permutation. Here we mock a reference to an element in an exterior object
        // remembering whether it needs to change sign.
        template<class X> struct exterior_accessor;

        template <typename X> std::ostream &operator << (std::ostream &o, exterior_accessor<X> x);
    }

    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    struct exterior : exterior_parent<X, dim, order>::type {
        using parent = exterior_parent<X, dim, order>::type;
        using parent::tuple;

        explicit operator tensor<X, dim, order> () const;

        // access an element as if it were a tensor.

        // all arguments must be size_type.
        template <typename ...sizes> requires (order == sizeof... (sizes))
        constexpr X operator [] (sizes... indices) const;

        // all arguments must be size_type.
        template <typename ...sizes> requires (order == sizeof... (sizes))
        constexpr exterior_accessor<X> operator [] (sizes... indices);

        template <bool is_const,
            typename val = std::conditional_t<is_const, const X, X>,
            typename ex = std::conditional_t<is_const,
                const exterior<X, dim, order> *,
                exterior<X, dim, order> *>> struct it;

        using iterator = it<false>;
        using const_iterator = it<true>;

        iterator begin ();
        iterator end ();

        const_iterator begin () const;
        const_iterator end () const;

    };

    template <Ring X, size_type dim, size_type order>
    requires requires (std::ostream &o, const X &x) {
        { o << x };
    } std::ostream &operator << (std::ostream &o, const exterior<X, dim, order> &x) {
        if constexpr (order == 0) {
            return o << x[];
        } else if constexpr (order == 1) {
            o << "{";
            auto i = x.begin ();
            while (true) {
                o << *i;
                i++;
                if (i == x.end ()) break;
                o << ", ";
            }
            return o << "}";
        } else {
            return tuple_print (o, static_cast<const exterior<X, dim, order>::parent &> (x));
        }
    }

    template <Ring X, size_type dim, size_type order>
    exterior<X, dim, order> inline operator - (const exterior<X, dim, order> &a, const exterior<X, dim, order> &b) {
        return a + -b;
    }

    template <Ring X, size_type dim, size_type order>
    exterior<X, dim, order> operator - (const exterior<X, dim, order> &x) {
        if constexpr (order == 0) {
            return exterior<X, dim, order> {-x.Value};
        } else if constexpr (order == 1) {
            return {-static_cast<const array<X, dim> &> (x)};
        } else {
            exterior<X, dim, order> result = x;
            for_each ([] (auto &val) {
                val = -val;
            }, static_cast<exterior<X, dim, order>::parent &> (result));
            return result;
        }
    }

    namespace {

        template<class X> struct exterior_accessor {
            X *Ptr;
            sign Signature;

            constexpr exterior_accessor (X &ref, sign s) : Ptr (&ref), Signature (s) {}

            constexpr operator X () const noexcept { return Signature == math::negative ? -(*Ptr) : (*Ptr); }

            constexpr exterior_accessor &operator = (const X &val) noexcept {
                *Ptr = Signature == math::negative ? -val : val;
                return *this;
            }

            constexpr exterior_accessor &operator += (const X &val) noexcept {
                *Ptr += Signature == math::negative ? -val : val;
                return *this;
            }

            constexpr exterior_accessor &operator -= (const X &val) noexcept {
                *Ptr -= Signature == math::negative ? -val : val;
                return *this;
            }

            constexpr exterior_accessor &operator *= (const X &val) noexcept {
                *Ptr *= val;
                return *this;
            }

            constexpr exterior_accessor &operator /= (const X &val) noexcept {
                *Ptr /= val;
                return *this;
            }

            constexpr bool operator == (const X &val) const {
                return X (*this) == val;
            }
        };

        template <typename X>
        std::ostream &operator << (std::ostream &o, exterior_accessor<X> x) {
            return o << X (x);
        }
    }

    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    template <bool is_const, typename val, typename ex>
    struct exterior<X, dim, order>::it {
        using value_type = val;
        using difference_type = int;

        value_type &operator * () const;

        value_type *operator -> () const {
            return &operator * ();
        }

        bool operator == (const it &e) const {
            return Exterior == e.Exterior && Indices == e.Indices;
        }

        it &operator ++ () {
            Indices = rest (Indices);
            if (size (Indices) == 0) Exterior = nullptr;
            return *this;
        }

        it operator ++ (int) {
            auto x = *this;
            ++(*this);
            return x;
        }

        // the end value
        it (): Exterior {nullptr}, Indices {} {}

        it (ex e): Exterior {e}, Indices {list<stack<size_type>> (sublists<size_type> {range<size_type> (0, dim - 1), order})} {}

    private:
        ex Exterior;
        list<stack<size_type>> Indices;
    };

    // scalar multiplication
    template <Ring X, size_type dim, size_type u>
    exterior<X, dim, u> operator * (const exterior<X, dim, u> &a, const X &b) {
        exterior<X, dim, u> result;
        auto ai = a.begin ();
        for (auto ri = result.begin (); ri != result.end (); ri++) {
            *ri = *ai * b;
            ai++;
        }
        return result;
    }

    // addition
    template <Ring X, size_type dim, size_type u>
    exterior<X, dim, u> operator + (const exterior<X, dim, u> &a, const exterior<X, dim, u> &b) {
        exterior<X, dim, u> result;
        auto ai = a.begin ();
        auto bi = b.begin ();
        auto re = result.end ();
        for (auto ri = result.begin (); ri != re; ri++) {
            *ri = *ai + *bi;
            ai++;
            bi++;
        }
        return result;
    }

    namespace {

        // we ensure that there are at least 2 arguments of size_type here but
        // that is necessarily true anyway since we have a special case for
        // exterior orders 0 and 1. Self can be either a const reference or
        // a reference to an exterior object.
        // result will be either the field element of the exterior object or
        // an exterior_accessor.
        template <size_type order, class Self, class... Sizes>
        constexpr auto access_exterior (Self &&self, size_type a, size_type b, Sizes... sizes);
    }

    // all arguments must be size_type.
    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    template <typename ...sizes> requires (order == sizeof... (sizes))
    constexpr X inline exterior<X, dim, order>::operator [] (sizes... indices) const {
        return access_exterior<order> (*this, indices...);
    }

    // all arguments must be size_type.
    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    template <typename ...sizes> requires (order == sizeof... (sizes))
    constexpr exterior_accessor<X> inline exterior<X, dim, order>::operator [] (sizes... indices) {
        return access_exterior<order> (*this, indices...);
    }

    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    exterior<X, dim, order>::iterator inline exterior<X, dim, order>::begin () {
        return iterator {this};
    }

    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    exterior<X, dim, order>::iterator inline exterior<X, dim, order>::end () {
        return iterator {};
    }

    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    exterior<X, dim, order>::const_iterator inline exterior<X, dim, order>::begin () const {
        return const_iterator {this};
    }

    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    exterior<X, dim, order>::const_iterator inline exterior<X, dim, order>::end () const {
        return const_iterator {};
    }

    namespace {

        // x can be either a const exterior & or an exterior &.
        template <size_type order, class Self>
        decltype (auto) exterior_get (Self &&x, slice<size_type> indices, size_type subtract = 0);

        template <size_type order, class Self, class F>
        void for_each (Self &&x, F &&f);

        template <typename it, typename sen>
        constexpr sign bubble_sort_with_signature (it begin, sen end);

        // we ensure that there are at least 2 arguments of size_type here but
        // that is necessarily true anyway since we have a special case for
        // exterior orders 0 and 1.
        template <size_type order, class Self, class... Sizes>
        constexpr auto access_exterior (Self &&self, size_type a, size_type b, Sizes... sizes) {
            cross<size_type> indices {a, b, static_cast<size_type> (sizes)...};
            sign signature = bubble_sort_with_signature (indices.begin (), indices.end ());
            // check for any duplicate indices.
            // we know we have at least two indices, so this will work.
            auto i = indices.begin ();
            auto j = i;
            j++;
            do {
                if (*j == *i) throw exception {"Indices to exterior object must all be different"};
                i = j;
                j++;
            } while (j != indices.end ());

            auto result = exterior_get<order> (self, indices);
            if constexpr (std::is_const_v<unref<Self>>) {
                return signature == sign::negative ? -result : result;
            } else {
                return exterior_accessor {exterior_get<order> (self, indices), signature};
            }
        }

        bool is_sorted (slice<size_type>);

        template <size_type... I> decltype (auto) inline get_element (auto &&x, std::index_sequence<I...>) {
            return std::forward<decltype (x)> (x)[I...];
        }

        list<size_type> complement (list<size_type> whole, list<size_type> part);

    }

    template <Ring X, size_type dim, size_type order> requires (order <= dim)
    template <bool is_const, typename val, typename ex>
    exterior<X, dim, order>::it<is_const, val, ex>::value_type inline
    &exterior<X, dim, order>::it<is_const, val, ex>::operator * () const {
        cross<size_type> indices = cross<size_type>::from (first (Indices));
        return exterior_get<order> (*Exterior, indices);
    }

    template <Ring X, size_type dim, size_type order>
    X inline contract (const exterior<X, dim, order> &a, const exterior<X, dim, dim - order> &b) {
        return get_element (a ^ b, std::make_index_sequence<order> {});
    }

    // exterior product
    template <Ring X, size_type dim, size_type A, size_type B> requires (A + B <= dim)
    exterior<X, dim, A + B> operator ^ (const exterior<X, dim, A> &a, const exterior<X, dim, B> &b) {
        if constexpr (A == 0) {
            return b * a[];
        }

        if constexpr (B == 0) {
            return a * b[];
        }

        // first we form the outer product.
        exterior<exterior<X, dim, B>, dim, A> outer;

        auto oi = outer.begin ();
        auto ai = a.begin ();

        while (oi != outer.end ()) {
            *oi = b * *ai;
            oi++;
            ai++;
        }

        // now we populate the result.
        exterior<X, dim, A + B> result;
        auto ri = result.begin ();

        sublists<size_type> subs {range<size_type> (0, dim - 1), A + B};
        for (auto sub = subs.begin (); sub != subs.end (); sub++) {
            permutations<size_type> perms {cross<size_type> (*sub)};
            for (auto p = perms.begin (); p != perms.end (); p++) {
                // if the first A elements of p are sorted and the last B elements of p are sorted
                if (!is_sorted (slice<size_type> {p->data (), A}) ||
                    !is_sorted (slice<size_type> {p->data () + A, B})) continue;

                *ri += exterior_get<B> (
                    exterior_get<A> (outer, slice<size_type> {p->data (), A}),
                    slice<size_type> {p->data (), A + B}, A);
            }
            ri++;
        }

        return result;
    }

    template <Ring X, size_type dim, size_type order>
    requires requires (const X &x, const X &y) {
        {x * inner (x, y)};
    } exterior<X, dim, dim - order> operator * (const exterior<X, dim, order> &x) {
        exterior<X, dim, dim - order> result;
        list<size_type> dims = range<size_type> (0, dim - 1);
        for (const auto &sub : sublists<size_type> {dims, dim - order}) {
            cross<size_type> result_indices {sub};
            cross<size_type> input_indices {complement (dims, sub)};
            exterior_get<dim - order> (result, result_indices) = exterior_get<order> (x, input_indices);
        }

        return result;
    }

    namespace {

        template <size_type order, class Self>
        decltype (auto) exterior_get (Self &&x, slice<size_type> indices, size_type subtract) {
            if constexpr (order == 0)
                return x[];
            else if constexpr (order == 1)
                return x[indices[0] - subtract];
            else {
                using tuple = unref<Self>::parent;
                return apply_at (
                    static_cast<std::conditional_t<
                        std::is_const_v<unref<Self>>, const tuple&, tuple&>
                    > (x),
                    [&](auto &&sub) -> decltype (auto) {
                        return exterior_get<order - 1> (
                            std::forward<decltype (sub)> (sub),
                            indices.drop (1),
                            indices[0] + 1);
                    },
                    indices[0] - subtract);
            }
        }

        // there is also a merge sort version of this if we need it.
        template <typename it, typename sen>
        constexpr sign bubble_sort_with_signature (it begin, sen end) {
            int swaps = 0;
            it i = begin;
            while (true) {
                it j = i;
                j++;
                if (j == end) return swaps % 2 == 0 ? sign::positive : sign::negative;
                do {
                    if (*j < *i) {
                        std::swap (*i, *j);
                        swaps++;
                    }
                    j++;
                } while (j != end);
                i++;
            }
        }

        bool is_sorted (slice<size_type> x) {
            if (x.size () < 2) return true;
            auto i = x.begin ();
            auto last = *i;
            i++;
            do {
                if (last > *i) return false;
            } while (i != x.end ());
            return true;
        }

        template <size_type order, class Self, class F>
        void for_each (Self &&x, F &&f) {
            if constexpr (order == 0) {
                f (x[]);
            } else if constexpr (order == 1) {
                for (auto &n : x) f (n);
            } else {
                using tuple = unref<Self>::parent;
                data::for_each (
                    static_cast<std::conditional_t<
                        std::is_const_v<unref<Self>>, const tuple&, tuple&>
                    > (x),
                    [&](auto &&sub) {
                        for_each<order - 1> (std::forward<decltype (sub)> (sub), std::forward<decltype (f)> (f));
                    });
            }
        }
    }
}
