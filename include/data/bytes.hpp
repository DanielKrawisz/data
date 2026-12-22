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

/*
 *
 * Reading and writing:
 *
 * - bytestring<word> is designed to work with reader<word> and writer<word>.
 *
 * - For any types that can be written to a writer<word> using operator<<,
 *   write<bytes> (value1, value2, ...) constructs a bytestring by writing
 *   those values to a writer and collecting the resulting words. The
 *   resulting bytestring type may be any type that is move constructible
 *   from std::vector<word>.
 *
 * - read<bytes> (reader<word>&, size_t) constructs a bytestring by reading
 *   the specified number of words from a reader. As with write<bytes>, the
 *   resulting bytestring type may be any type that is move constructible
 *   from std::vector<word>.
 *
 * These reading and writing functions provide a convenient way to construct
 * complete bytestrings without exposing intermediate storage or requiring
 * callers to manage partially initialized sequences.
 */

/*
 * A bytestring<word> is a sequence of words satisfying std::unsigned_integral
 * with bytes = bytestring<byte>. It is designed to represent raw data.
 *
 * bytestring<word> is designed to be extensible, allowing more specific
 * bytestring types to inherit its construction mechanisms and provide their
 * own interfaces and invariants. It is designed to work with
 * reader<word> and writer<word>.
 *
 * Construction
 *
 * A bytestring is designed to be constructed all at once, rather than
 * incrementally modified. This ensures that it never needs to represent an
 * incomplete or uninitialized sequence of data.
 *
 * bytestring<word> inherits its constructors from cross<word>, including:
 *
 * - bytestring()
 * - bytestring(size, fill)
 * - bytestring(size, size_t => word)
 * - bytestring(begin, end, size_t => word)
 * - bytestring(begin, end, increment, size_t => word)
 * - Construction from std::vector<word> by move.
 *
 * See cross.hpp for details and examples of these constructors.
 *
 * A hex_string can be converted directly to bytes. This conversion is
 * available for bytestring<byte> (bytes), not arbitrary bytestring<word>.
 *
 * Example:
 *
 *     bytes b = hex_string{"deadbeef"};
 *
 * Reading and writing
 *
 * The read and write functions provide convenient ways to construct complete
 * bytestrings from readers and writers, without exposing intermediate storage.
 *
 * write<bytes> constructs a bytestring by writing its arguments to a
 * writer<byte>. Any types supporting operator<< with writer<byte> can be
 * written this way.
 *
 * Example:
 *
 *     bytes b = write<bytes>(value1, value2, value3);
 *
 * read<bytes> constructs a bytestring by reading the specified number of
 * words from a reader<word>.
 *
 * Example:
 *
 *     bytes b = read<bytes>(reader, size);
 *
 * Both read and write can construct any bytestring type that is
 * move constructible from std::vector<word>, not just bytes.
 *
 * To copy a bytestring, use write rather than constructing a new
 * bytestring from the existing one:
 *
 *     bytes copy = write<bytes>(original);
 *
 * This uses the writer interface to serialize the original into a new
 * bytestring.
 *
 *     write an empty result
 *         write<result> ();
 *
 *     Provide a series of serializable values and write them in
 *     sequence to the result.
 *         write<result> (series, of, serializable, values...);
 */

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

    template <moved_vector_constructible bytes, Word word>
    bytes read (reader<word> &r, size_t size);

    template <Word word>
    bytestring<word> read (reader<word> &r, size_t size);

    template <moved_vector_constructible bytes>
    bytes write ();

    template <moved_vector_constructible bytes, typename... P>
    requires (Serializable<P, unref<decltype (std::declval<bytes> ()[0])>> && ...) && (sizeof...(P) > 0)
    bytes write (P &&...p);

    template <moved_vector_constructible bytes>
    bytes write (size_t size);

    template <moved_vector_constructible bytes, typename... P>
    requires (Serializable<P> && ...) && (sizeof...(P) > 0)
    bytes write (size_t size, P &&...p);

    template <moved_vector_constructible bytes, typename F>
    requires std::invocable<F, writer<byte> &> && (!Serializable<F, byte>)
    bytes inline write (size_t, F &&f);

    /*
     * use write<result> => result to write some data with a lazy writer.
     *
     *     Write a bytes of a given sizes from the given arguments.
     *     (size_t is not serializable so there is no confusing here.)
     *         write<result> (size_t, series, of, serializable, values...);
     *
     */

    template <Word word>
    bytestring<word> inline read (reader<word> &r, size_t size) {
        return read<bytestring<word>, word> (r, size);
    }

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
    requires (Serializable<P> && ...) && (sizeof...(P) > 0)
    bytes inline write (size_t size, P &&...p) {
        std::vector<byte> b (size);
        {
            iterator_writer w (b.begin (), b.end ());
            write_to_writer (w, std::forward<P> (p)...);
            if (w.Begin != w.End) throw exception {} << "failed to fill written data with the expected size.";
        }
        return bytes (std::move (b));
    }

    template <moved_vector_constructible bytes, Word word>
    bytes inline read (reader<word> &r, size_t size) {
        std::vector<word> w (size);
        r.read (w.data (), size);
        return bytes (std::move (w));
    }

    template <moved_vector_constructible bytes, typename F>
    requires std::invocable<F, writer<byte> &> && (!Serializable<F, byte>)
    bytes inline write (size_t size, F &&f) {
        std::vector<byte> v (size);
        iterator_writer w {v.begin (), v.end ()};
        f (w);
        return bytes (std::move (v));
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
