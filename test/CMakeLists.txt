cmake_minimum_required (VERSION 3.16)

# Back compatibility for VERSION range
if (${CMAKE_VERSION} VERSION_LESS 3.12)
  cmake_policy (VERSION ${CMAKE_MAJOR_VERSION}.${CMAKE_MINOR_VERSION})
endif ()

include (GoogleTest)

add_executable (
    unit_tests

    # we put these first even though they don't belong here because
    # they take such a long time so we want to get them started first.
    conversions.cpp
    numbers.cpp
    number_theory.cpp
    modular.cpp                  # TODO: A condition is commented out.
    finite_field.cpp             # TODO: make typed test.
    exterior.cpp
    rational.cpp                 # TODO: fill in more details

    # These tests only require data_core for the components being tested.
    # other components may be used for the tests themselves.
    maybe_either.cpp
    store.cpp
    exception.cpp
    cross.cpp
    linked_stack.cpp             # TODO: ensure we check the interface by argument lookup and in data::
                                 #       ensure that we can use this type in a pure functional way.
    list.cpp                     # TODO: contains commented tests
                                 #       ensure that we can use this type in a pure functional way.
    ordered_sequence.cpp         # TODO: contains commented tests
                                 #       ensure that we can use this type in a pure functional way.
    tree.cpp                     # TODO: contains commented tests
                                 #       ensure that we can use this type in a pure functional way.
    set.cpp                      # TODO: Need to test each function more precisely, like in list
                                 #       ensure that we can use this type in a pure functional way.
    map.cpp                      # TODO: Need to test each function more precisely, like in list
                                 #       ensure that we can use this type in a pure functional way.
    priority_queue.cpp           # TODO: Contains commented test cases
                                 #       ensure that we can use this type in a pure functional way.
    functional_interfaces.cpp    # TODO: contains commented tests
                                 #       We can eventually get rid of this file entirely.
    empty.cpp                    # TODO: Contains notes
    take.cpp                     # TODO: ensure we check the interface by argument lookup and in data::
    reverse.cpp                  # TODO: Contains commented test cases
    contains.cpp                 # TODO: Contains commented test cases
    sort.cpp
    get.cpp
    for_each.cpp                 # TODO: could be more thorough
    replace.cpp                  # TODO: need more tests
    select.cpp
    lift.cpp                     # TODO: could be more thorough
    transpose.cpp
    flatten.cpp                  # TODO: contains commented tests
    permutation.cpp              # TODO: Need to test each function more precisely, like in list
    combinatorics.cpp

    # string
    integer_format.cpp
    bytes.cpp
    write.cpp                    # TODO: there is a lot commented out.
    hex.cpp
    base64.cpp
    ASCII.cpp
    stream.cpp
    endian.cpp

    # numbers
    carry.cpp
    bounded.cpp                  # TODO: should be typed test, has commented sections
    N_bytes.cpp
    Z_bytes.cpp
    unbounded_sequences.cpp
    float.cpp
    #conversions.cpp
    #numbers.cpp
    N.cpp
    Z.cpp
    bit_ops.cpp                  # TODO: Contains commented test cases
    decimal.cpp                  # TODO: need to include bounded numbers.
    hexidecimal.cpp              # TODO: stuff is commented out
    base58.cpp
    string_numbers.cpp
    infinite.cpp                 # TODO: should be a typed test.
    division.cpp
    Bitcoin_numbers.cpp          # TODO: should be a typed test.
    power.cpp                    # TODO: should be a typed test.
    extended_euclidian.cpp
    Eratosthenes.cpp
    prime_factor.cpp
    #number_theory.cpp

    # math
    #rational.cpp                 # TODO: fill in more details
    Caylay_Dickson.cpp           # TODO: Uncomment and expand. constexpr
    sign.cpp                     # TODO: Contains commented test cases and should be a typed test
    abs.cpp                      # TODO: should be a typed test.
    roots.cpp                    # TODO: should be a typed test. Extend to rationals and prime fields.
    #modular.cpp                  # TODO: A condition is commented out.
    limits.cpp                   # TODO: cases are commented out.
    polynomial.cpp               # TODO: cases are commented out.
    #finite_field.cpp             # TODO: make typed test.
    matrix.cpp
    algebra.cpp
    GF2X.cpp
    #exterior.cpp
    #elliptic_curve.cpp

    #TODO there is nothing here that checks point.hpp and elliptic_curve.hpp
    # geometry
)

if (DATA_CRYPTO)

  target_sources (
    unit_tests

    PRIVATE

    RSA.cpp
    Rabin.cpp

    ElGamel.cpp
    DSA.cpp

  )

endif ()

target_link_libraries (unit_tests PRIVATE data gtest_main gmock)

target_link_libraries (unit_tests PRIVATE stdc++exp)

gtest_discover_tests (unit_tests DISCOVERY_MODE PRE_TEST)

if (OPTIONAL_TESTS)
    add_subdirectory (optional)
endif ()

target_compile_options (unit_tests PRIVATE
    $<$<CXX_COMPILER_ID:GNU>:-ftemplate-depth=2048>
    $<$<CXX_COMPILER_ID:Clang>:-ftemplate-depth=2048>
    $<$<CXX_COMPILER_ID:AppleClang>:-ftemplate-depth=2048>
    $<$<CXX_COMPILER_ID:MSVC>:/constexpr:depth2048>
)

