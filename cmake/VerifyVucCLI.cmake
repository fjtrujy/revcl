execute_process(COMMAND "${REVCL_BINARY}" RESULT_VARIABLE status OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr TIMEOUT 10)
if(NOT "${status}" STREQUAL "255" OR NOT stdout MATCHES "^VUC 2004\\.1" OR NOT stderr STREQUAL "")
  message(FATAL_ERROR "VUC banner: exit ${status}\n${stdout}\n${stderr}")
endif()
