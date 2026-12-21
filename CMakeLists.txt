cmake_minimum_required(VERSION 4.0 FATAL_ERROR)

set(CMAKE_CXX_EXTENSIONS off)
set(CMAKE_EXPORT_COMPILE_COMMANDS on)

message(STATUS "Building on ${CMAKE_BUILD_TYPE} mode...")

if(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    set(CMAKE_OSX_ARCHITECTURES arm64)
endif()

foreach(
    level
    MAJOR
    MINOR
    PATCH
)
    file(
        STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/source/Version.hpp"
        axiom_${level}
        REGEX "^#define AXIOM_${level}_VERSION [0-9]+$"
    )
    if(NOT axiom_${level})
        message(FATAL_ERROR "Unable to determine Axiom's ${level} version")
    endif()
    string(
        REGEX MATCH "([0-9]+)"
        axiom_version_${level}
        "${axiom_${level}}"
    )
endforeach()

project(
    Axiom VERSION "${axiom_version_MAJOR}.${axiom_version_MINOR}.${axiom_version_PATCH}"
    LANGUAGES CXX
)
include(CTest)

if(MSVC)
    foreach(var CMAKE_CXX_FLAGS CMAKE_CXX_FLAGS_DEBUG CMAKE_CXX_FLAGS_RELEASE)
        string(REPLACE "/EHsc" "" ${var} "${${var}}")
    endforeach()
endif()

set(AXIOM_SYMLINK
    COMMAND ${CMAKE_COMMAND} -E create_symlink
    "${CMAKE_BINARY_DIR}/compile_commands.json"
    "${CMAKE_CURRENT_SOURCE_DIR}/compile_commands.json"
)
list(APPEND AXIOM_SYMLINK
    COMMAND ${CMAKE_COMMAND} -E create_symlink
        "${CMAKE_BINARY_DIR}/Axiom"
        "${CMAKE_CURRENT_SOURCE_DIR}/Axiom"
)
add_custom_target(create_symlink ${AXIOM_SYMLINK})

file(GLOB_RECURSE AXIOM_SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp"
)
add_executable(Axiom ${AXIOM_SOURCES})

if(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    target_compile_definitions(Axiom PRIVATE axiom_darwin=)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    target_compile_definitions(Axiom PRIVATE
    _CRT_SECURE_NO_WARNINGS=
    WIN32_LEAN_AND_MEAN=
    axiom_windows=
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions(Axiom PRIVATE axiom_linux=)
else()
    message(FATAL_ERROR
    "Unsupported system: ${CMAKE_SYSTEM_NAME}. Axiom currently supports Windows, Linux, and macOS"
    )
endif()

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" ARCH_LOWER)
if(ARCH_LOWER MATCHES "^(x86_64|amd64)$")
    target_compile_definitions(Axiom PRIVATE axiom_amd64=)
elseif(ARCH_LOWER MATCHES "^(aarch64|arm64)$")
    target_compile_definitions(Axiom PRIVATE axiom_arm64=)
else()
    message(FATAL_ERROR
    "Unknown architecture: ${CMAKE_SYSTEM_PROCESSOR}. Axiom only recognizes amd64 and arm64")
endif()

target_include_directories(Axiom PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/source")

if(MSVC)
    target_compile_options(Axiom PRIVATE /std:c++latest)
else()
    target_compile_features(Axiom PRIVATE cxx_std_26)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    target_compile_options(Axiom PRIVATE
    -Werror
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -fno-rtti
    -fno-exceptions
    )
    if(CMAKE_SYSTEN_NAME STREQUAL "Windows")
        target_compile_definitions(Axiom PRIVATE _UNICODE=)
        target_compile_options(Axiom PRIVATE -municode)
    endif()
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "GNU")
        target_compile_options(Axiom PRIVATE
        -Werror
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
        -Wshadow
        -fno-rtti
        -fno-exceptions
        )
        if(CMAKE_SYSTEN_NAME STREQUAL "Windows")
            target_compile_definitions(Axiom PRIVATE _UNICODE=)
            target_compile_options(Axiom PRIVATE -municode)
        endif()
    else()
        message(FATAL_ERROR
        "Unsupported Clang's front-end variant: ${CMAKE_CXX_COMPILER_FRONTEND_VARIANT}. Axiom currently supports GNU Clang"
        )
    endif()
elseif(MSVC)
    target_compile_definitions(Axiom PRIVATE _HAS_EXCEPTIONS=0)
    target_link_options(Axiom PRIVATE /nologo)
    target_compile_options(Axiom PRIVATE
    /nologo
    /options:strict
    /bigobj
    /volatile:iso
    /utf-8
    /Zc:preprocessor
    /W4
    /WX
    /permissive-
    /Zc:__cplusplus
    /Zc:checkGwOdr
    /GR-
    /EHs-c-
    )
else()
    message(FATAL_ERROR
    "Unsupported C++ compiler: ${CMAKE_CXX_COMPILER_ID}. Axiom currently supports GNU GCC, GNU Clang, or MSVC"
    )
endif()

get_property(AXIOM_MULTI GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(AXIOM_MULTI)
    target_compile_definitions(Axiom PRIVATE $<$<CONFIG:Debug>:axiom_debug=>)
    if(MSVC)
        target_compile_options(Axiom PRIVATE $<$<CONFIG:Debug>:/Zi /Od> $<$<CONFIG:Release>:/GL /Ox>)
        target_link_options(Axiom PRIVATE $<$<CONFIG:Debug>:/DEBUG> $<$<CONFIG:Release>:/LTCG>)
    else()
        target_compile_options(Axiom PRIVATE $<$<CONFIG:Debug>:-g -O0> $<$<CONFIG:Release>:-O3>)
        target_link_options(Axiom PRIVATE $<$<CONFIG:Debug>:-g>)
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
            target_compile_options(Axiom PRIVATE $<$<CONFIG:Release>:-flto=auto>)
            target_link_options(Axiom PRIVATE $<$<CONFIG:Release>:-flto=auto>)
        else()
            target_compile_options(Axiom PRIVATE $<$<CONFIG:Release>:-flto=full>)
            target_link_options(Axiom PRIVATE $<$<CONFIG:Release>:-flto=full>)
        endif()
    endif()
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(Axiom PRIVATE axiom_debug=)
    if(MSVC)
        target_compile_options(Axiom PRIVATE /Zi /Od)
        target_link_options(Axiom PRIVATE /DEBUG)
    else()
        target_compile_options(Axiom PRIVATE -g -O0)
        target_link_options(Axiom PRIVATE -g)
    endif()
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        target_compile_options(Axiom PRIVATE /GL /Ox)
        target_link_options(Axiom PRIVATE /LTCG)
    else()
        target_compile_options(Axiom PRIVATE -O3)
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
            target_compile_options(Axiom PRIVATE -flto=auto)
            target_link_options(Axiom PRIVATE -flto=auto)
        else()
            target_compile_options(Axiom PRIVATE -flto=full)
            target_link_options(Axiom PRIVATE -flto=full)
        endif()
    endif()
else()
    message(FATAL_ERROR "Unsupported configuration. Axiom currently supports Debug and Release.")
endif()

if(BUILD_TESTING)
    add_subdirectory(test)
endif()