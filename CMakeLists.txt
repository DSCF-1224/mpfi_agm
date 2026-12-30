cmake_minimum_required(VERSION 3.10)

project(mpfi_agm LANGUAGES C)



if (NOT CMAKE_BUILD_TYPE)
    message(FATAL_ERROR "`CMAKE_BUILD_TYPE` not specified")
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_C_FLAGS_DEBUG "-O0 -g")
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_C_FLAGS_RELEASE "-O3")
else()
    message(FATAL_ERROR "Invalid `CMAKE_BUILD_TYPE`: ${CMAKE_BUILD_TYPE}")
endif()

message(STATUS "CMAKE_BUILD_TYPE      : ${CMAKE_BUILD_TYPE}"      )
message(STATUS "CMAKE_C_FLAGS         : ${CMAKE_C_FLAGS}"         )
message(STATUS "CMAKE_C_FLAGS_DEBUG   : ${CMAKE_C_FLAGS_DEBUG}"   )
message(STATUS "CMAKE_C_FLAGS_RELEASE : ${CMAKE_C_FLAGS_RELEASE}" )



# Warnings for all targets
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Wbad-function-cast
    -Wcast-align
    -Wcast-qual
    -Wconversion
    -Wdouble-promotion
    -Wfloat-equal
    -Wformat=2
    -Wmissing-prototypes
    -Wnull-dereference
    -Wold-style-definition
    -Wpointer-arith
    -Wredundant-decls
    -Wshadow
    -Wsign-conversion
    -Wstrict-prototypes
    -Wswitch-default
    -Wswitch-enum
    -Wundef
    -Wunused-macros
    -Wvla
    -Wwrite-strings
)

if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_compile_options(
        -Walloc-zero
        -Warith-conversion
        -Wduplicated-branches
        -Wduplicated-cond
        -Wjump-misses-init
        -Wlogical-op
        -Wtrampolines
        -fanalyzer
    )
elseif(CMAKE_C_COMPILER_ID STREQUAL "Clang")
    add_compile_options(
        -Wdocumentation
        -Wdocumentation-pedantic
    )
endif()



# Find GMP and MPFR using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(GMP REQUIRED gmp)
pkg_check_modules(MPFR REQUIRED mpfr)

# MPFI doesn't have pkg-config, so we find it manually
find_library(MPFI_LIBRARY NAMES mpfi REQUIRED)
find_path(MPFI_INCLUDE_DIR mpfi.h REQUIRED)



# Compiled library target for mpfi_agm
add_library(mpfi_agm src/mpfi_agm.c)

target_include_directories(mpfi_agm PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(mpfi_agm PRIVATE
    ${GMP_LIBRARIES}
    ${MPFR_LIBRARIES}
    ${MPFI_LIBRARY}
)



# Option to build tests and examples
option(BUILD_TESTING "Build tests" ON)
option(BUILD_EXAMPLES "Build examples" ON)

# Enable `ctest`, and `ctest -T memcheck` with valgrind
set(MEMORYCHECK_COMMAND_OPTIONS "--leak-check=full --error-exitcode=1")
include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
