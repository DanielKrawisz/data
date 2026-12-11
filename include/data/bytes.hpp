// Copyright (c) 2019-2022 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <data/stream.hpp>
#include <data/cross.hpp>
#include <data/encoding/hex.hpp>
#include <data/arithmetic/arithmetic.hpp>

#include <functional>
#include <tuple>
#include <type_traits>
#include <utility>

namespace data {

    template <Word word> struct bytestring;

    using bytes = bytestring<byte>;

    // print to screen

    template <Word word>
    std::ostream &operator << (std::ostream &o, const bytestring<byte> &s);

    // read and write from stream.

    template <Word word>
    writer<word> &operator << (writer<word> &w, const bytestring<word> &x);

    template <Word word>
    reader<word> &operator >> (reader<word> &r, bytestring<word> &x);

    template <Word word>
    bytestring<word> read (reader<word> &r, size_t);

    // bit operations.

    template <Word word>
    bytestring<word> operator ~ (const bytestring<word> &b);

    template <Word word>
    bytestring<word> operator << (const bytestring<word> &b, int32 i);

    template <Word word>
    bytestring<word> operator >> (const bytestring<word> &b, int32 i);

    template <Word word>
    struct bytestring : public cross<word> {
        using cross<word>::cross;

        bytestring (const bytestring &) = default;
        bytestring (bytestring &&) = default;
        bytestring &operator = (const bytestring &) = default;
        bytestring &operator = (bytestring &&) = default;

        bytestring (slice<const word> v): cross<word> {cross<word>::from (v)} {}

        operator slice<const word> () const;

        operator slice<word> ();

        bytestring &bit_negate ();

        void bit_shift_left (uint32 x, bool fill = false);
        void bit_shift_right (uint32 x, bool fill = false);
    };

    // something that can be move-constructed via a vector.
    template <typename bytes>
    concept moved_vector_constructible = requires (std::vector<unref<decltype (std::declval<bytes> ()[0])>> &&v) {
            { bytes {std::move (v)} };
        };

    /*
     * use write<result> to write some data with a lazy writer.
     *
     *     write an empty result
     *         write<result> ();
     *
     *     Provide a series of serializable values and write them in
     *     sequence to the result.
     *         write<result> (series, of, serializable, values...);
     *
     *     Write a bytes of a given sizes from the given arguments.
     *     (size_t is not serializable so there is no confusing here.)
     *         write<result> (size_t, series, of, serializable, values...);
     *
     */

    template <moved_vector_constructible bytes>
    bytes inline write () {
        return bytes {};
    }

    template <moved_vector_constructible bytes>
    bytes inline write (size_t size) {
        if (size != 0) throw exception {} << "failed to fill written data with the expected size.";
        return bytes {};
    }

    template <moved_vector_constructible bytes, typename... P>
    bytes inline write (size_t size, P &&...p) {
        std::vector<byte> b (size);
        iterator_writer w (b.begin (), b.end ());
        write_to_writer (w, std::forward<P> (p)...);
        if (w.Begin != w.End) throw exception {} << "failed to fill written data with the expected size.";
        return bytes (std::move (b));
    }

    template <moved_vector_constructible bytes, typename... P>
    requires (Serializable<P> && ...) && (sizeof...(P) > 0)
    bytes inline write (P &&...p);

    template <moved_vector_constructible bytes, Word word>
    bytes inline read_from_stream (reader<word> &r, size_t size) {
        std::vector<word> w (size);
        r.read (w.data (), size);
        return bytes (std::move (w));
    }

    // Marks the position where read_bytestring should insert its buffer.
    //
    // The Size member specifies the number of X elements to allocate.
    // Exactly one read_size argument must be supplied to read_bytestring.
    struct read_size {
        size_t Size;
    };

    template <
        std::unsigned_integral X,
        typename F,
        typename... Args>
    auto read_bytestring (F &&function, Args &&...args);

    namespace {
        // Counts the read_size arguments in a parameter pack.
        template <typename... Args>
        inline constexpr size_t read_size_count =
            (size_t (std::is_same_v<std::remove_cvref_t<Args>, read_size>) + ... + 0);

        // Finds the index of the read_size argument.
        // This helper is only instantiated when exactly one such argument exists.
        template <size_t index, typename First, typename... Rest>
        struct read_size_index_impl {
            static constexpr size_t value =
                std::is_same_v<std::remove_cvref_t<First>, read_size>
                    ? index
                    : read_size_index_impl<index + 1, Rest...>::value;
        };

        template <size_t index, typename Last>
        struct read_size_index_impl<index, Last> {
            static constexpr size_t value = index;
        };

        template <typename... Args>
        inline constexpr size_t read_size_index =
            read_size_index_impl<0, Args...>::value;

        // The result is a tuple containing the bytestring and, if the callable
        // returns a value, that value. R is deliberately not decayed, so reference
        // return types remain references.
        template <typename X, typename R>
        using read_bytestring_result = std::conditional_t<
            std::is_void_v<R>,
            bytestring<X>,
            std::tuple<bytestring<X>, R>>;
    }

    // Invokes the callable with the buffer substituted for read_size.
    //
    // The pointer-and-size form is preferred. If it is not invocable, the
    // callable is instead invoked with a slice<X>.
    template <
        std::unsigned_integral X,
        typename F,
        typename... Args>
    auto read_bytestring (F &&function, Args &&...args)
    {
        static_assert (
            read_size_count<Args...> == 1,
            "read_bytestring requires exactly one read_size argument"
        );

        constexpr size_t index = read_size_index<Args...>;

        // Capture the requested buffer size before forwarding the arguments.
        auto arguments = std::forward_as_tuple (
            std::forward<Args> (args)...
        );

        const size_t size = std::get<index> (arguments).Size;

        std::vector<X> buffer (size);
        // Expands one argument into a tuple.
        // The read_size argument becomes either (X *, size_t) or slice<X>.
        auto expand_argument = [&] <size_t I> () {
            if constexpr (I == index) {
                return std::tuple<X *, size_t> {
                    buffer.data (), buffer.size ()
                };
            } else {
                return std::forward_as_tuple (
                    std::get<I> (arguments)
                );
            }
        };

        // Concatenate the expanded arguments and invoke the callable.
        auto invoke = [&] <size_t... I> (std::index_sequence<I...>) {
            auto expanded = std::tuple_cat (
                expand_argument.template operator()<I> ()...
            );

            return [&] <size_t... J> (std::index_sequence<J...>) {
                if constexpr (std::invocable<
                    F,
                    decltype (std::get<J> (expanded))...
                    >) {
                    return std::invoke (
                        std::forward<F> (function),
                                        std::get<J> (expanded)...
                    );
                    } else {
                        // Replace the pointer-and-size pair with a slice.
                        auto sliced = [&] <size_t... K> (std::index_sequence<K...>) {
                            return std::tuple_cat (
                                [&] <size_t L> () {
                                    if constexpr (L == index)
                                        return std::tuple<slice<X>> {
                                            slice<X> {buffer.data (), buffer.size ()}
                                        };
                                    else
                                        return std::forward_as_tuple (
                                            std::get<L> (arguments)
                                        );
                                }.template operator()<K> ()...
                            );
                        } (std::make_index_sequence<sizeof...(Args)> {});

                        return [&] <size_t... K> (std::index_sequence<K...>) {
                            return std::invoke (
                                std::forward<F> (function),
                                                std::get<K> (sliced)...
                            );
                        } (std::make_index_sequence<std::tuple_size_v<
                        decltype (sliced)
                        >> {});
                    }
            } (std::make_index_sequence<std::tuple_size_v<
            decltype (expanded)
            >> {});
        };

        using R = decltype (
            invoke (std::make_index_sequence<sizeof...(Args)> {})
        );

        if constexpr (std::is_void_v<R>) {
            invoke (std::make_index_sequence<sizeof...(Args)> {});

            return bytestring<X> {std::move (buffer)};
        } else {
            decltype (auto) result =
                invoke (std::make_index_sequence<sizeof...(Args)> {});

            return std::tuple<bytestring<X>, R> {
                bytestring<X> {std::move (buffer)},
                std::forward<R> (result)
            };
        }
    }

    template <Word word>
    inline bytestring<word>::operator slice<const word> () const {
        return slice<const word> {this->data (), this->size ()};
    }

    template <Word word>
    inline bytestring<word>::operator slice<word> () {
        return {this->data (), this->size ()};
    }

    template <Word word>
    bytestring<word> inline &bytestring<word>::bit_negate () {
        arithmetic::bit_negate<word> (this->begin (), this->end (), this->begin ());
        return *this;
    }

    template <Word word>
    writer<word> inline &operator << (writer<word> &w, const bytestring<word> &x) {
        w.write (x.data (), x.size ());
        return w;
    }

    template <Word word>
    reader<word> inline &operator >> (reader<word> &r, bytestring<word> &x) {
        r.read (x.data (), x.size ());
        return r;
    }

    template <Word word>
    bytestring<word> operator ~ (const bytestring<word> &b) {
        bytestring n (b);
        n.bit_negate ();
        return n;
    }

    template <Word word>
    bytestring<word> operator << (const bytestring<word> &b, int32 i) {
        bytestring n (b);
        if (i < 0) n.bit_shift_right (-i);
        else n.bit_shift_left (i);
        return n;
    }

    template <Word word>
    bytestring<word> operator >> (const bytestring<word> &b, int32 i) {
        bytestring n (b);
        if (i < 0) n.bit_shift_left (-i);
        else n.bit_shift_right (i);
        return n;
    }

    template <Word word>
    void inline bytestring<word>::bit_shift_left (uint32 x, bool fill) {
        arithmetic::Words<endian::big, word> (slice<word> (*this)).bit_shift_left (x, fill);
    }

    template <Word word>
    void inline bytestring<word>::bit_shift_right (uint32 x, bool fill) {
        arithmetic::Words<endian::big, word> (slice<word> (*this)).bit_shift_right (x, fill);
    }

    template <Word word>
    std::ostream inline &operator << (std::ostream &o, const bytestring<word> &s) {
        return o << "\"" << encoding::hex::write (slice<const word> (s)) << "\"";
    }
}

#include <data/array.hpp>
#include <data/arithmetic/words.hpp>

namespace data {

    template <endian r, typename word, size_t ... sizes> struct oriented;

    template <endian r, Word word>
    struct oriented<r, word> : public bytestring<word> {
        using bytestring<word>::bytestring;
        oriented (bytestring<word> &&x) : bytestring<word> {std::move (x)} {}

        oriented (const oriented &) = default;
        oriented (oriented &&) = default;
        oriented &operator = (const oriented &) = default;
        oriented &operator = (oriented &&) = default;

        using words_type = arithmetic::Words<r, word>;

        words_type words () {
            return words_type {slice<word> (*this)};
        }

        const words_type words () const {
            return words_type {slice<word> (*const_cast<oriented*> (this))};
        }
    };

    // all constructors constexpr
    template <endian r, Word word, size_t size>
    struct oriented<r, word, size> : public bytes_array<word, size> {
        using bytes_array<word, size>::bytes_array;
        constexpr oriented (const bytes_array<word, size> &x) : bytes_array<word, size> {x} {}
        oriented (bytes_array<word, size> &&x) : bytes_array<word, size> {std::move (x)} {}

        oriented (const oriented &) = default;
        oriented (oriented &&) = default;
        oriented &operator = (const oriented &) = default;
        oriented &operator = (oriented &&) = default;

        using words_type = arithmetic::Words<r, word>;

        constexpr words_type words () {
            return words_type {slice<word> (*this)};
        }

        constexpr const words_type words () const {
            return words_type {slice<word> (*const_cast<oriented*> (this))};
        }
    };

}
