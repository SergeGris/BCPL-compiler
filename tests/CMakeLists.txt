# 🚀 MODERNIZED BCPL COMPILER TEST SUITE
# Complete Validation of Tech Debt Elimination
# Copyright (c) 2025 BCPL Modernization Team

cmake_minimum_required(VERSION 3.20)

message(STATUS "🧪 Building comprehensive modernization test suite...")

# ============================================================================
# TEST CONFIGURATION
# ============================================================================

# Include test framework
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(CHECK check)
endif()

if(NOT CHECK_FOUND)
    message(STATUS "📦 Installing minimal test framework...")
    # Use minimal built-in testing approach
    set(TEST_FRAMEWORK "minimal")
else()
    set(TEST_FRAMEWORK "check")
    message(STATUS "✅ Using libcheck test framework")
endif()

# Include centralized options
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../cmake)
include(Options)

# ============================================================================
# MODERNIZATION VALIDATION TESTS
# ============================================================================

# Consolidated test executable built from all unit test sources
set(TEST_SOURCES
    bcpl_tests.c
    test_architecture.c
    test_assembly_elimination.c
    test_ocode_reader.c
    test_intcode_reader.c
    test_cintcode_reader.c
    test_mintcode_reader.c
    test_bcir_roundtrip.c
    test_bcir_load_store.c
    test_bcir_unary_shift.c
    test_bcir_bytes.c
    test_cintcode_emit.c
    test_mintcode_emit.c
    test_memory.c          # Vector allocation and refcount tests
    test_memory_safety.c
    test_performance.c
    test_platform_abstraction.c
    test_runtime.c
)

add_executable(bcpl_tests ${TEST_SOURCES})

target_include_directories(bcpl_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src/include
    ${CMAKE_SOURCE_DIR}/src/runtime
)

target_link_libraries(bcpl_tests PRIVATE bcpl_runtime ocode_reader intcode_reader cintcode_reader mintcode_reader bcir)

target_compile_definitions(bcpl_tests PRIVATE
    BCPL_TEST_BUILD=1
    BCPL_MODERNIZED=1
    BCPL_C23_RUNTIME=1
    BCPL_NO_ASSEMBLY=1
    BCPL_UNIVERSAL_PLATFORM=1
    BCPL_SINGLE_BINARY=1
)
target_compile_options(bcpl_tests PRIVATE
    ${BCPL_BASE_C_FLAGS}
    ${BCPL_ARCH_FLAGS}
    -DBITS=${BCPL_ARCH_BITS}
    -DBCPL_PLATFORM_${BCPL_PLATFORM}=1
    -DTARGET_ARCH_${TARGET_ARCH}=1
)

# Apply optional tooling flags
apply_tooling_flags(bcpl_tests)

# ============================================================================
# TEST EXECUTION
# ============================================================================

add_test(NAME bcpl_tests COMMAND bcpl_tests)

# llcg smoke test (only when target exists)
if(TARGET llcg)
  # Create a CMake script to run llcg with pointer sample and assert output contains expected patterns
  set(LLCG_SMOKE ${CMAKE_CURRENT_BINARY_DIR}/llcg_smoke.cmake)
  file(WRITE ${LLCG_SMOKE} "\
set(PROG \"$<TARGET_FILE:llcg>\")\n\
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/in.ocode \"42 1\\n47\\n42 7\\n83\\n42 1\\n47\\n8\\n\")\n\
execute_process(COMMAND \"${CMAKE_COMMAND}\" -E cat ${CMAKE_CURRENT_BINARY_DIR}/in.ocode COMMAND \"${PROG}\" OUTPUT_VARIABLE IR OUTPUT_STRIP_TRAILING_WHITESPACE)\n\
string(FIND \"${IR}\" ldat POS)\n\
if(POS LESS 0)\n  message(FATAL_ERROR \"llcg smoke: expected 'ldat' in IR\")\nendif()\n")

  add_test(NAME llcg_smoke COMMAND ${CMAKE_COMMAND} -P ${LLCG_SMOKE})
endif()

# ============================================================================
# INTEGRATION TESTS
# ============================================================================

# Test the complete compiler build
add_test(NAME compiler_integration
         COMMAND ${CMAKE_COMMAND} 
                 --build ${CMAKE_BINARY_DIR} 
                 --target all)

# Test BCPL compilation with modernized runtime
if(EXISTS ${CMAKE_SOURCE_DIR}/test_hello.bcpl AND EXISTS ${CMAKE_BINARY_DIR}/src/bcplc)
    add_test(NAME bcpl_compilation
             COMMAND ${CMAKE_BINARY_DIR}/src/bcplc
                     ${CMAKE_SOURCE_DIR}/test_hello.bcpl
             WORKING_DIRECTORY ${CMAKE_BINARY_DIR})

    set_tests_properties(bcpl_compilation PROPERTIES
        DEPENDS compiler_integration)
endif()

# ============================================================================
# SUCCESS REPORTING
# ============================================================================

message(STATUS "")
message(STATUS "🎯 Test Suite Configuration Complete!")
message(STATUS "✅ Runtime modernization tests")
message(STATUS "✅ Platform compatibility tests") 
message(STATUS "✅ Performance validation tests")
message(STATUS "✅ Assembly elimination tests")
message(STATUS "✅ Integration tests")
message(STATUS "")
message(STATUS "Run tests with: make test")
message(STATUS "")

