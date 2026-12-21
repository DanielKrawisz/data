

# everything
add_library (data INTERFACE)
add_library (Data::data ALIAS data)

# functional data structures, arrays
add_library (core INTERFACE)
add_library (Data::core ALIAS core)

# strings, bits etc
add_library (string STATIC)
add_library (Data::string ALIAS string)

# numbers, like it says
add_library (numbers STATIC)
add_library (Data::numbers ALIAS numbers)

set_target_properties (string PROPERTIES
  OUTPUT_NAME "data_string"
)

set_target_properties (numbers PROPERTIES
  OUTPUT_NAME "data_numbers"
)

# uncomment the following line to enable printing the stack trace
# target_link_libraries(numbers PRIVATE stdc++exp)

target_include_directories (
  core

  INTERFACE

  $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated/>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_sources (
  string

  PRIVATE

  encoding/hex.cpp
  encoding/utf8.cpp
  string.cpp
  encoding/base64.cpp
)

target_compile_features (string PUBLIC cxx_std_23)
set_target_properties (string PROPERTIES CXX_EXTENSIONS ON)

target_link_libraries (
  string

  PUBLIC

  Data::core
  ctre
)

target_sources (numbers PRIVATE
  ../NTL/Z.cpp
  ../NTL/random.cpp
  math/number/NTL/Z.cpp
  math/number/NTL/GMP.cpp
)

target_sources (
  numbers

  PRIVATE

  encoding/base58.cpp
  encoding/integer.cpp

)

target_compile_features (numbers PUBLIC cxx_std_23)
set_target_properties (numbers PROPERTIES CXX_EXTENSIONS ON)

target_link_libraries (
  numbers

  PUBLIC

  Data::string
  ctre
  NTL::NTL
  GMP::GMP

  PRIVATE

  rotella
  gmpxx
)

target_compile_definitions (
  numbers
  PUBLIC
  DATA_CRYPTO=$<BOOL:${DATA_CRYPTO}>
)

# crypto, optional library
if (DATA_CRYPTO)
  add_library (crypto STATIC)
  add_library (Data::crypto ALIAS crypto)

  set_target_properties (crypto PROPERTIES
    OUTPUT_NAME "data_crypto"
  )

  target_compile_features (crypto PUBLIC cxx_std_23)
  set_target_properties (crypto PROPERTIES CXX_EXTENSIONS ON)

  target_sources (
    crypto

    PRIVATE

    ../openssl/Z.cpp
    ../cryptopp/Z.cpp
    math/number/CryptoPP/random.cpp
    math/number/OpenSSL/random.cpp
    crypto/NIST/DER.cpp

  )

  target_link_libraries (
    crypto

    PUBLIC

    Data::numbers
    Data::core
    OpenSSL::SSL
    OpenSSL::Crypto
    CryptoPP::CryptoPP
  )
endif ()

target_link_libraries (
  data

  INTERFACE

  Data::numbers
)

if (DATA_CRYPTO)
  target_link_libraries (
    data

    INTERFACE

    Data::crypto
  )
endif ()

configure_file (
    ${PROJECT_SOURCE_DIR}/include/data/version.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/data/version.hpp
)

get_target_property (OUT Data::data LINK_LIBRARIES)

include (GNUInstallDirs)

# copy include directory into install destination
install (
  DIRECTORY ${PROJECT_SOURCE_DIR}/include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

set (DATA_TARGETS
    data
    numbers
    string
    core
    rotella
)

if (DATA_CRYPTO)
    list (APPEND DATA_TARGETS crypto)
endif ()

install (
    TARGETS ${DATA_TARGETS}
    EXPORT DataTargets
    ARCHIVE
)

install (
  FILES ${CMAKE_CURRENT_BINARY_DIR}/generated/data/version.hpp
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/data
)

install (
  EXPORT DataTargets
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/data
  FILE dataTargets.cmake
  NAMESPACE Data::
)

include (CMakePackageConfigHelpers)

# generate the config file that includes the exports
configure_package_config_file (${CMAKE_CURRENT_SOURCE_DIR}/Config.cmake.in
  "${CMAKE_CURRENT_BINARY_DIR}/dataConfig.cmake"
  INSTALL_DESTINATION "lib/cmake/dataFunctions"
  NO_SET_AND_CHECK_MACRO
  NO_CHECK_REQUIRED_COMPONENTS_MACRO
)

write_basic_package_version_file (
  "${CMAKE_CURRENT_BINARY_DIR}/dataConfigVersion.cmake"
  COMPATIBILITY AnyNewerVersion
)

install (FILES
  ${CMAKE_CURRENT_BINARY_DIR}/dataConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/dataConfigVersion.cmake
  DESTINATION lib/cmake/data
)

set (CPACK_PACKAGE_VENDOR "Daniel Krawisz")
set (CPACK_PACKAGE_CONTACT "email@example.com")
set (CPACK_PACKAGE_DESCRIPTION "functional data structures")
include (CPack)

include(GNUInstallDirs)
