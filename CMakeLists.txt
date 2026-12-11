cmake_minimum_required(VERSION 3.16)

# Trình biên dịch g++ (đặt trước project)
if(NOT WIN32 AND NOT CMAKE_CXX_COMPILER)
  set(CMAKE_CXX_COMPILER /usr/bin/g++)
endif()

project(nt2205_lab05 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(MSVC)
  add_compile_options(/utf-8)
endif()
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# OpenSSL: đường dẫn cố định (Windows: -DOPENSSL_ROOT_DIR=...)
if(NOT WIN32)
  set(OPENSSL_ROOT_DIR       /usr                                     CACHE PATH     "")
  set(OPENSSL_INCLUDE_DIR    /usr/include                             CACHE PATH     "")
  set(OPENSSL_CRYPTO_LIBRARY /usr/lib/x86_64-linux-gnu/libcrypto.so.3 CACHE FILEPATH "")
endif()
find_package(OpenSSL 3.0 REQUIRED COMPONENTS Crypto)
message(STATUS "OpenSSL version : ${OPENSSL_VERSION}")
message(STATUS "OpenSSL include : ${OPENSSL_INCLUDE_DIR}")
message(STATUS "OpenSSL libcrypto: ${OPENSSL_CRYPTO_LIBRARY}")

# Thư viện: libnt_hash.so / nt_hash.dll
add_library(nt_hash SHARED src/nt_hash.cpp)
target_link_libraries(nt_hash PRIVATE OpenSSL::Crypto)
target_compile_definitions(nt_hash PRIVATE OPENSSL_API_COMPAT=30000)
set_target_properties(nt_hash PROPERTIES CXX_VISIBILITY_PRESET hidden)

# Chương trình: hashcli, avalanche
add_executable(hashcli src/hashcli.cpp)
target_link_libraries(hashcli PRIVATE nt_hash)
add_executable(avalanche src/avalanche.cpp)
target_link_libraries(avalanche PRIVATE nt_hash)

# Output vào lab05/bin
set_target_properties(nt_hash hashcli avalanche PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
  LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
  ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin
  BUILD_RPATH "$ORIGIN")
