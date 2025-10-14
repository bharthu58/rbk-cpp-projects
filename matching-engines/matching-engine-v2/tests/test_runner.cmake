# file: project_root/test/test_runner.cmake
cmake_policy(SET CMP0054 NEW) # Required for modern CMake

# Parse command line arguments
foreach(arg ${ARGN})
    if(arg MATCHES "--executable")
        set(EXECUTABLE_PATH ${ARGN_REST})
    elseif(arg MATCHES "--input")
        set(INPUT_FILE ${ARGN_REST})
    elseif(arg MATCHES "--output")
        set(OUTPUT_FILE ${ARGN_REST})
    endif()
endforeach()

# Execute the test program with redirection
execute_process(
    COMMAND "${EXECUTABLE_PATH}"
    INPUT_FILE "${INPUT_FILE}"
    OUTPUT_FILE "${OUTPUT_FILE}"
    RESULT_VARIABLE RESULT
)

# Propagate non-zero exit codes from the executable
if(NOT "${RESULT}" STREQUAL "0")
    message(FATAL_ERROR "Test executable failed with exit code: ${RESULT}")
endif()
