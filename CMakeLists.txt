# Copyright (c) 2026 The kido contributors
# SPDX-License-Identifier: Apache-2.0 OR MIT

cmake_minimum_required(VERSION 3.20)
project(kmtl-proto VERSION 1.0.0 LANGUAGES C)

option(KMTL_PROTO_BUILD_TESTS "Build C11 wire ABI and SHM allocator unit tests" ON)

add_library(kmtl_shm STATIC src/kmtl_shm.c)
add_library(kmtl-proto::kmtl_shm ALIAS kmtl_shm)

set_target_properties(kmtl_shm PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF
  POSITION_INDEPENDENT_CODE ON
)
target_include_directories(kmtl_shm
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_options(kmtl_shm PRIVATE -Wall -Wextra -Werror)

include(GNUInstallDirs)

set(PREFIX "${CMAKE_INSTALL_PREFIX}")
set(LIBDIR "${CMAKE_INSTALL_FULL_LIBDIR}")
set(INCLUDEDIR "${CMAKE_INSTALL_FULL_INCLUDEDIR}")
set(VERSION "${PROJECT_VERSION}")
configure_file(kmtl-proto.pc.in "${CMAKE_CURRENT_BINARY_DIR}/kmtl-proto.pc" @ONLY)

install(FILES
  include/kmtl_proto.h
  include/kmtl_shm.h
  DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)
install(TARGETS kmtl_shm
  ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)
install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/kmtl-proto.pc"
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig"
)

if(KMTL_PROTO_BUILD_TESTS)
  enable_testing()

  add_executable(kmtl_proto_abi_test tests/kmtl_proto_abi_test.c)
  set_target_properties(kmtl_proto_abi_test PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
  )
  target_include_directories(kmtl_proto_abi_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
  target_compile_options(kmtl_proto_abi_test PRIVATE -Wall -Wextra -Werror)
  add_test(NAME kmtl_proto_abi_test COMMAND kmtl_proto_abi_test)

  add_executable(kmtl_shm_test tests/kmtl_shm_test.c)
  set_target_properties(kmtl_shm_test PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
  )
  target_link_libraries(kmtl_shm_test PRIVATE kmtl_shm)
  target_compile_options(kmtl_shm_test PRIVATE -Wall -Wextra -Werror)
  add_test(NAME kmtl_shm_test COMMAND kmtl_shm_test)
endif()
