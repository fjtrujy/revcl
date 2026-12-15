cmake_minimum_required(VERSION 3.23)

option(REVCL_HISTORICAL "Reproduce the original VCL binary with RH9 GCC 3.2.2" OFF)
option(REVCL_HISTORICAL_VUC "Reproduce original VUC with archived Debian GCC 3.3.3" OFF)
if(REVCL_HISTORICAL AND REVCL_HISTORICAL_VUC)
  message(FATAL_ERROR "Choose either historical VCL or historical VUC, not both in one build directory")
endif()
if(REVCL_HISTORICAL_VUC)
  project(REVCL LANGUAGES NONE)
  include(CTest)
  set(REVCL_VUC_COMPILER "${CMAKE_CURRENT_SOURCE_DIR}/tmp/vuc-toolchain/g++-period" CACHE FILEPATH "Archived GCC 3.3.3 wrapper")
  set(REVCL_VUC_PERIOD_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/tmp/vuc-toolchain/period-link" CACHE PATH "Authenticated historical linker/runtime root")
  if(NOT EXISTS "${REVCL_VUC_COMPILER}" OR NOT EXISTS "${REVCL_VUC_PERIOD_ROOT}/usr/bin/as")
    message(FATAL_ERROR "Bootstrap the VUC period toolchain or set REVCL_VUC_COMPILER and REVCL_VUC_PERIOD_ROOT")
  endif()
  find_program(REVCL_VUC_PYTHON NAMES python3 REQUIRED)
  set(_vuc_output "${CMAKE_CURRENT_BINARY_DIR}/vuc")
  set(_vuc_sha_command "${CMAKE_COMMAND}" "-DREVCL_BINARY=${_vuc_output}"
    "-DREVCL_SHA_FILE=${CMAKE_CURRENT_SOURCE_DIR}/tools/vuc/vuc.sha256"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifySha.cmake")
  add_custom_target(vuc-byte-exact ALL
    COMMAND "${REVCL_VUC_PYTHON}" "${CMAKE_CURRENT_SOURCE_DIR}/vuc/scripts/build_byte_exact_vuc.py"
      --compiler "${REVCL_VUC_COMPILER}" --period-root "${REVCL_VUC_PERIOD_ROOT}"
      --work-dir "${CMAKE_CURRENT_BINARY_DIR}/objects" --output "${_vuc_output}" --skip-gate
    COMMAND ${_vuc_sha_command}
    BYPRODUCTS "${_vuc_output}" VERBATIM USES_TERMINAL)
  if(BUILD_TESTING)
    add_test(NAME vuc-exact-sha256 COMMAND ${_vuc_sha_command})
    add_test(NAME vuc-historical-compiler-override-necessity COMMAND "${CMAKE_COMMAND}"
      "-DREVCL_VUC_BUILD=${CMAKE_CURRENT_BINARY_DIR}"
      "-DREVCL_VUC_COMPILER=${REVCL_VUC_COMPILER}"
      "-DREVCL_VUC_PERIOD_ROOT=${REVCL_VUC_PERIOD_ROOT}"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/AuditHistoricalVucOverrides.cmake")
    set_tests_properties(vuc-historical-compiler-override-necessity PROPERTIES TIMEOUT 180)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/archive/upstream/vuc/downloads/X86linux_vuc2004_1.zip")
      add_test(NAME vuc-whole-elf COMMAND "${REVCL_VUC_PYTHON}"
        "${CMAKE_CURRENT_SOURCE_DIR}/vuc/scripts/whole_elf_gate.py" --candidate "${_vuc_output}")
    endif()
  endif()
  return()
endif()

project(REVCL LANGUAGES CXX)
include(CTest)
include(config/vcl-link-order.cmake)

list(LENGTH VCL_SOURCES VCL_SOURCE_COUNT)
if(NOT VCL_SOURCE_COUNT EQUAL 131)
  message(FATAL_ERROR "Expected 131 VCL translation units, got ${VCL_SOURCE_COUNT}")
endif()

# Native builds link both independent programs. Historical VCL uses GCC 3.2.2;
# historical VUC is built separately using its own period compiler and linker.
if(NOT REVCL_HISTORICAL)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/vuc/config/source_units.tsv")
  file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/vuc/config/source_units.tsv" _vuc_units)
  list(REMOVE_AT _vuc_units 0)
  set(VUC_SOURCES)
  foreach(_line IN LISTS _vuc_units)
    if(_line MATCHES "^([^	]+)\\.cpp	")
      list(APPEND VUC_SOURCES "vuc/src/${CMAKE_MATCH_1}.cpp")
    endif()
  endforeach()
  list(LENGTH VUC_SOURCES VUC_SOURCE_COUNT)
  if(NOT VUC_SOURCE_COUNT EQUAL 22)
    message(FATAL_ERROR "Expected 22 VUC translation units, got ${VUC_SOURCE_COUNT}")
  endif()
  add_executable(vuc ${VUC_SOURCES} vuc/src/NativeCompatibility.cpp)
  target_include_directories(vuc PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vuc/src")
  target_compile_definitions(vuc PRIVATE REVCL_VUC_NATIVE_ABI)
  target_compile_options(vuc PRIVATE -std=gnu++98 -O2 -Wno-write-strings)
  target_link_libraries(vuc PRIVATE m)
  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(vuc PRIVATE -fpermissive)
  endif()
  if(BUILD_TESTING)
    add_executable(vuc-ownership-test vuc/tests/native_ownership.cpp
      vuc/src/ASTNode.cpp vuc/src/NativeCompatibility.cpp)
    target_include_directories(vuc-ownership-test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vuc/src")
    target_compile_definitions(vuc-ownership-test PRIVATE REVCL_VUC_NATIVE_ABI)
    target_compile_options(vuc-ownership-test PRIVATE -std=gnu++98)
    add_test(NAME vuc-native-ownership COMMAND vuc-ownership-test)
    enable_language(C)
    add_executable(vuc-corpus-generator vuc/tests/native_corpus.c)
    set_target_properties(vuc-corpus-generator PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED YES)
    add_test(NAME vuc-native-corpus COMMAND "${CMAKE_COMMAND}"
      "-DREVCL_BINARY=$<TARGET_FILE:vuc>" "-DREVCL_GENERATOR=$<TARGET_FILE:vuc-corpus-generator>"
      "-DREVCL_OUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/vuc-fixture-results"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyVucCorpus.cmake")
    set_tests_properties(vuc-native-corpus PROPERTIES TIMEOUT 300)
    add_executable(vuc-value-test vuc/tests/native_value.cpp
      vuc/src/Value.cpp vuc/src/ASTNode.cpp vuc/src/MLGameString.cpp
      vuc/src/MLHashTable.cpp vuc/src/NativeCompatibility.cpp)
    target_include_directories(vuc-value-test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vuc/src")
    target_compile_definitions(vuc-value-test PRIVATE REVCL_VUC_NATIVE_ABI)
    target_compile_options(vuc-value-test PRIVATE -std=gnu++98)
    foreach(scenario parsing arithmetic comparisons casts-formatting numeric-conversions)
      add_test(NAME "vuc-native-value-${scenario}" COMMAND vuc-value-test "${scenario}")
    endforeach()
    add_test(NAME vuc-cli-banner COMMAND "${CMAKE_COMMAND}"
      "-DREVCL_BINARY=$<TARGET_FILE:vuc>" -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyVucCLI.cmake")
    foreach(scenario Diagnostics Module)
      string(TOLOWER "${scenario}" scenario_name)
      add_test(NAME "vuc-${scenario_name}" COMMAND "${CMAKE_COMMAND}"
        "-DREVCL_BINARY=$<TARGET_FILE:vuc>" "-DREVCL_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
        "-DREVCL_OUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/vuc-fixture-results"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyVuc${scenario}.cmake")
      set_tests_properties("vuc-${scenario_name}" PROPERTIES TIMEOUT 60)
    endforeach()
    foreach(_name identifier_240 identifier_260 identifier_1020 identifier_1100 identifier_9000
                  asm_long_line asm_many_lines asm_components asm_limit_65535 asm_limit_65536
                  asm_unclosed asm_missing_brace comment_long comment_eof comment_nested
                  comment_unterminated comment_no_newline module_bad_count module_negative_count
                  module_truncated module_missing_bracket module_bad_type module_long_token
                  module_partial_type module_bad_suffix module_array_junk module_void_variable
                  module_function_type module_void_parameter module_duplicate module_array_return
                  module_array_overflow module_bad_identifier
                  ast_deep_chain ast_shallow_chain parser_stack_limit flat_long_block
                  index_divide_zero index_valid index_hex array_hex_length array_decimal_leading_zero
                  index_at_bound index_arithmetic_bound index_negative array_short_source array_copy_prefix
                  array_length_overflow integer_literal_overflow float_literal_overflow
                  empty_loop empty_if missing_source output_directory
                  export_directory filename_directory_dot filename_251 filename_252)
      add_test(NAME "vuc-robustness-${_name}" COMMAND "${CMAKE_COMMAND}"
        "-DREVCL_BINARY=$<TARGET_FILE:vuc>"
        "-DREVCL_OUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/vuc-fixture-results" "-DREVCL_CASE=${_name}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyVucRobustness.cmake")
      set_tests_properties("vuc-robustness-${_name}" PROPERTIES TIMEOUT 20)
    endforeach()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
      "${CMAKE_CURRENT_SOURCE_DIR}/vuc/tests/fixtures/output.sha256")
    file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/vuc/tests/fixtures/output.sha256" _vuc_fixture_hashes)
    foreach(_fixture IN LISTS _vuc_fixture_hashes)
      if(NOT _fixture MATCHES "^[0-9a-f]+  ([a-z0-9_-]+)\\.vcl$")
        message(FATAL_ERROR "Invalid VUC fixture manifest entry: ${_fixture}")
      endif()
      set(_name "${CMAKE_MATCH_1}")
      add_test(NAME "vuc-fixture-${_name}" COMMAND "${CMAKE_COMMAND}"
        "-DREVCL_BINARY=$<TARGET_FILE:vuc>" "-DREVCL_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
        "-DREVCL_OUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/vuc-fixture-results" "-DREVCL_CASE=${_name}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyVucFixture.cmake")
      set_tests_properties("vuc-fixture-${_name}" PROPERTIES TIMEOUT 20)
    endforeach()
  endif()
endif()

add_executable(vcl ${VCL_SOURCES})
target_include_directories(vcl PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/src/include")
target_link_libraries(vcl PRIVATE m)

if(REVCL_HISTORICAL)
  if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" OR NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "i386")
    message(FATAL_ERROR "Historical mode requires cmake/toolchains/rh9.cmake")
  endif()
  # Use the existing, independently validated build.json as the sole source
  # of historical compiler flags. CMake 3.23 supports JSON parsing natively.
  file(READ "${CMAKE_CURRENT_SOURCE_DIR}/config/build.json" _build_json)
  string(JSON _num_common LENGTH "${_build_json}" cxxflags)
  math(EXPR _last_common "${_num_common} - 1")
  set(_common_flags)
  foreach(_i RANGE 0 ${_last_common})
    string(JSON _flag GET "${_build_json}" cxxflags ${_i})
    list(APPEND _common_flags "${_flag}")
  endforeach()
  target_compile_options(vcl PRIVATE ${_common_flags})

  string(JSON _num_units LENGTH "${_build_json}" units)
  math(EXPR _last_unit "${_num_units} - 1")
  foreach(_i RANGE 0 ${_last_unit})
    string(JSON _source MEMBER "${_build_json}" units ${_i})
    string(JSON _num_unit_flags LENGTH "${_build_json}" units "${_source}")
    set(_unit_extra)
    math(EXPR _last_flag "${_num_unit_flags} - 1")
    foreach(_j RANGE 0 ${_last_flag})
      string(JSON _flag GET "${_build_json}" units "${_source}" ${_j})
      list(APPEND _unit_extra "${_flag}")
    endforeach()
    set_source_files_properties("${_source}" PROPERTIES COMPILE_OPTIONS "${_unit_extra}")
  endforeach()
  add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/vcl.stripped"
    COMMAND "${CMAKE_STRIP}" -o "${CMAKE_CURRENT_BINARY_DIR}/vcl.stripped" "$<TARGET_FILE:vcl>"
    DEPENDS vcl
    VERBATIM)
  add_custom_target(vcl-stripped ALL DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/vcl.stripped")
  if(BUILD_TESTING)
    add_test(NAME exact-sha256
      COMMAND "${CMAKE_COMMAND}"
      "-DREVCL_BINARY=${CMAKE_CURRENT_BINARY_DIR}/vcl.stripped"
      "-DREVCL_SHA_FILE=${CMAKE_CURRENT_SOURCE_DIR}/tools/rh9/vcl.sha256"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifySha.cmake")
    # Historical per-file exceptions should disappear when equivalent C++
    # reconstruction makes them unnecessary. Verify their necessity by
    # substituting one plain-flag object at the same link position each time.
    add_test(NAME historical-compiler-override-necessity
      COMMAND "${CMAKE_COMMAND}"
      "-DREVCL_HISTORICAL_BUILD=${CMAKE_CURRENT_BINARY_DIR}"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/AuditHistoricalCompilerOverrides.cmake")
    set_tests_properties(historical-compiler-override-necessity
      PROPERTIES TIMEOUT 180)
  endif()
else()
  # Modern builds follow the native 64-bit host ABI. The sole 32-bit
  # configuration is the historical GCC 3.2.2 Docker reproduction above.
  if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR
      "Modern VCL requires a 64-bit target. Use the historical Docker "
      "toolchain to reproduce the original 32-bit Linux executable.")
  endif()
  target_compile_definitions(vcl PRIVATE REVCL_VCL_NATIVE_ABI)
  target_compile_options(vcl PRIVATE -std=gnu++98 -O2 -Wno-write-strings)
  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(vcl PRIVATE -fpermissive)
  elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    # Clang ignores GCC 3.2's deferred inline pragma, so expose the actual
    # function definitions to main.cpp without altering the historic source.
    set_source_files_properties(src/main.cpp PROPERTIES COMPILE_OPTIONS
      "-include;${CMAKE_CURRENT_SOURCE_DIR}/src/RegWeb_inline.h")
  endif()

  if(BUILD_TESTING)
    # Native CMake/CTest validation does not require a Python interpreter.
    # The Python tests under tests/unit exercise optional decompilation tools,
    # not the VCL executable, and remain available to developers separately.
    add_test(NAME project-configuration
      COMMAND "${CMAKE_COMMAND}"
        "-DREVCL_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyProject.cmake")
    add_test(NAME cli-help
      COMMAND "${CMAKE_COMMAND}"
        "-DREVCL_BINARY=$<TARGET_FILE:vcl>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyCLI.cmake")
    foreach(scenario preprocessor output_files partial_decode)
      add_test(NAME "vcl-native-ownership-${scenario}" COMMAND "${CMAKE_COMMAND}"
        "-DREVCL_BINARY=$<TARGET_FILE:vcl>" "-DREVCL_OUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/fixture-results"
        "-DREVCL_CASE=${scenario}" -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyVclNativeOwnership.cmake")
      set_tests_properties("vcl-native-ownership-${scenario}" PROPERTIES TIMEOUT 25)
    endforeach()

    # Individual fixture tests check the complete generated stdout SHA,
    # correct status, and errors using CMake's execute_process/file(SHA256).
    # The archived macro-heavy input needs MASP and is tested separately.
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/cases.json" _cases_json)
    string(JSON _case_count LENGTH "${_cases_json}")
    math(EXPR _last_case "${_case_count} - 1")
    foreach(_i RANGE 0 ${_last_case})
      string(JSON _case_name GET "${_cases_json}" ${_i} name)
      string(JSON _archived ERROR_VARIABLE _archive_error GET "${_cases_json}" ${_i} archive)
      if(NOT _archive_error)
        continue()
      endif()
      add_test(NAME "fixture-${_case_name}"
        COMMAND "${CMAKE_COMMAND}"
          "-DREVCL_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}"
          "-DREVCL_OUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/fixture-results"
          "-DREVCL_BINARY=$<TARGET_FILE:vcl>"
          "-DREVCL_CASE=${_case_name}"
          -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/VerifyFixture.cmake")
      set_tests_properties("fixture-${_case_name}" PROPERTIES TIMEOUT 20)
    endforeach()
  endif()
endif()
