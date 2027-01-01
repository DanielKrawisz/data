    // Copyright (c) 2024 Daniel Krawisz
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#pragma once

#include <concepts>
#include <data/stack.hpp>
#include <data/stream.hpp>
#include <data/bytes.hpp>

namespace data {

    template <moved_vector_constructible bytes, std::integral word = unref<decltype (std::declval<bytes> ()[0])>>
    class lazy_writer;

    using lazy_bytes_writer = lazy_writer<bytes, byte>;

    using lazy_bytes_writer = lazy_writer<bytes, byte>;

    // lazy writer can be used without knowing the size
    // of the data to be written beforehand.
    template <moved_vector_constructible bytes, std::integral word>
    class lazy_writer : public writer<word> {
        bytes &Bytes;
        size_type Capacity;
        stack<std::vector<word>> Parts;

    public:
        size_type Written {0};

        lazy_writer (bytes &b, size_type capacity = 1024 / sizeof (word)) noexcept: Bytes {b}, Capacity {capacity}, Parts {} {
            Parts >>= std::vector<word> {};
            Parts.first ().reserve (capacity);
        }

        void write (const word* b, size_type size) final override {
            Written += size;

            std::vector<word> *current = &first (Parts);
            size_type remaining = current->capacity () - current->size ();

            if (remaining < size) {
                current->insert (current->end (), b, b + remaining);
                size -= remaining;
                Parts >>= std::vector<word> {};
                current = &first (Parts);
                current->reserve (size > Capacity ? size : Capacity);
            }

            current->insert (current->end (), b, b + size);
        }

        ~lazy_writer () {
            std::vector<word> v (Written);

            // we get a warning if we don't do this special case.
            if (Written == 0) {
                Bytes = bytes {};
                return;
            }

            iterator_writer vv {v.begin (), v.end ()};
            for (const std::vector<word> &b : reverse (Parts)) vv.write (b.data (), b.size ());
            Bytes = bytes {std::move (v)};
        }
    };

    /*
     * use write<result> to write some data with a lazy writer.
     *
     *     provide a function that takes a Writer as an argument and
     *     the result will be this funciton applied to a lazy_bytes_writer
     *         write<result> (function that takes a writer);
     *
     */

    // apply function provided with a writer that will write the result.
    template <moved_vector_constructible bytes, typename F>
    requires std::invocable<F, lazy_writer<bytes> &> && (!Serializable<F>)
    bytes inline write (F &&f) {
        return build_with<bytes, lazy_writer<bytes>> (std::forward<F> (f));
    }

    template <moved_vector_constructible bytes, typename... P>
    requires (Serializable<P, unref<decltype (std::declval<bytes> ()[0])>> && ...) && (sizeof...(P) > 0)
    bytes inline write (P &&...p) {
        return build<bytes, lazy_writer<bytes>> (p...);
    }

}
