add_custom_target(
    run_tests
    COMMAND "${CMAKE_CTEST_COMMAND}"
    --output-on-failure
    -C "$<CONFIG>"
    -R "^axiom_test_"
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    USES_TERMINAL
    VERBATIM
)

function(
    axiom_test
    TEST_SOURCE
)
    cmake_path(
        ABSOLUTE_PATH TEST_SOURCE
        BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        NORMALIZE
        OUTPUT_VARIABLE TEST_SOURCE_ABS
    )
    file(
        RELATIVE_PATH REL_PATH "${CMAKE_CURRENT_SOURCE_DIR}"
        "${TEST_SOURCE_ABS}"
    )
    string(MAKE_C_IDENTIFIER "${REL_PATH}" TARGET_SUFFIX)
    set(TARGET_NAME "axiom_test_${TARGET_SUFFIX}")

    add_executable("${TARGET_NAME}" "${TEST_SOURCE_ABS}" ${ARGN})
    
    if(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        target_compile_definitions(${TARGET_NAME} PRIVATE axiom_darwin=)
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Windows")
        target_compile_definitions(${TARGET_NAME} PRIVATE
        _CRT_SECURE_NO_WARNINGS=
        WIN32_LEAN_AND_MEAN=
        axiom_windows=
        )
    else()
        target_compile_definitions(${TARGET_NAME} PRIVATE axiom_linux=)
    endif()

    string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" ARCH__LOWER)
    if(ARCH__LOWER MATCHES "^(x86_64|amd64)$")
        target_compile_definitions(${TARGET_NAME} PRIVATE axiom_amd64=)
    else()
        target_compile_definitions(${TARGET_NAME} PRIVATE axiom_arm64=)
    endif()

    target_include_directories(${TARGET_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/source")

    if(MSVC)
        target_compile_options(${TARGET_NAME} PRIVATE /std:c++latest)
    else()
        target_compile_features(${TARGET_NAME} PRIVATE cxx_std_26)
    endif()
    
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
        target_compile_options(${TARGET_NAME} PRIVATE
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
            target_compile_definitions(${TARGET_NAME} PRIVATE _UNICODE=)
            target_compile_options(${TARGET_NAME} PRIVATE -municode)
        endif()
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        target_compile_options(${TARGET_NAME} PRIVATE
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
            target_compile_definitions(${TARGET_NAME} PRIVATE _UNICODE=)
            target_compile_options(${TARGET_NAME} PRIVATE -municode)
        endif()
    else()
        target_compile_definitions(${TARGET_NAME} PRIVATE _HAS_EXCEPTIONS=0)
        target_link_options(${TARGET_NAME} PRIVATE /nologo)
        target_compile_options(${TARGET_NAME} PRIVATE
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
    endif()

    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_definitions(${TARGET_NAME} PRIVATE axiom_debug=)
    endif()

    add_test(
        NAME "${TARGET_NAME}"
        COMMAND "${TARGET_NAME}"
    )
    add_dependencies(run_tests "${TARGET_NAME}")

endfunction()

