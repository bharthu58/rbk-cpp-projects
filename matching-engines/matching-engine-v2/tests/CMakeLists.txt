# Enable CTest and the testing infrastructure
enable_testing()

add_executable(largetest
    largetest.cpp 
)

# Store paths in variables for clarity
set(TESTDIR ${CMAKE_CURRENT_SOURCE_DIR})
set(BUILDDIR ${CMAKE_CURRENT_BINARY_DIR})
set(EXE $<TARGET_FILE:matching-engine-v2>)
set(LARGETEST_EXE $<TARGET_FILE:largetest>)

set(TC	testcancel)
set(TP	testprint)
set(TM	testmodify)
set(TB	testbuy)
set(TS	testsell)
set(TL	testlarge)
set(TLV	50)

# test of CANCEL..
add_test(
  NAME TEST_CANCEL
  COMMAND ${CMAKE_COMMAND} -E ${CMAKE_CURRENT_SOURCE_DIR}/run_test_and_compare.sh $(BUILDDIR)/$(EXE) $(TESTDIR)/$(TC).dat $(BUILDDIR)/$(TC).tmp $(TESTDIR)/$(TC).cor
)
set_tests_properties(TEST_CANCEL PROPERTIES DEPENDS "matching-engine-v2")


# #
# # Test for CANCEL functionality
# #
# set(TEST_NAME CANCEL_test)
# set(TEST_INPUT_FILE "${TESTDIR}/CANCEL.dat")
# set(TEST_GOLDEN_FILE "${TESTDIR}/CANCEL.cor")
# set(TEST_OUTPUT_FILE "${BUILDDIR}/CANCEL.tmp")

# # Add the test
# add_test(
#     NAME "${TEST_NAME}"
#     # Use cmake -E to execute a series of commands in a cross-platform way.
#     # The -P flag runs a CMake script file.
#     COMMAND "${CMAKE_COMMAND}" -E chdir "${BUILDDIR}"
#     COMMAND "${CMAKE_COMMAND}" -E remove "${TEST_OUTPUT_FILE}" # Clean up any old output file
#     COMMAND "${CMAKE_COMMAND}" -E echo "Unit testing for functionality of CANCEL: matching-engine-v2"
#     # Execute the program, redirecting input and output.
#     # We use a custom test wrapper script to handle I/O redirection.
#     COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_SOURCE_DIR}/test_runner.cmake"
#             --executable "${EXE}"
#             --input "${TEST_INPUT_FILE}"
#             --output "${TEST_OUTPUT_FILE}"
#     # Compare the generated output with the golden file.
#     COMMAND "${CMAKE_COMMAND}" -E compare_files "${TEST_GOLDEN_FILE}" "${TEST_OUTPUT_FILE}"
# )
# # Ensure the test executable is built before running the test
# set_tests_properties("${TEST_NAME}" PROPERTIES DEPENDS "matching-engine-v2")


# #
# # Test for PRINT functionality
# #
# set(TEST_NAME PRINT_test)
# set(TEST_INPUT_FILE "${TESTDIR}/PRINT.dat")
# set(TEST_GOLDEN_FILE "${TESTDIR}/PRINT.cor")
# set(TEST_OUTPUT_FILE "${BUILDDIR}/PRINT.tmp")

# # Add the test
# add_test(
#     NAME "${TEST_NAME}"
#     COMMAND "${CMAKE_COMMAND}" -E chdir "${BUILDDIR}"
#     COMMAND "${CMAKE_COMMAND}" -E remove "${TEST_OUTPUT_FILE}"
#     COMMAND "${CMAKE_COMMAND}" -E echo "Unit testing for functionality of PRINT: matching-engine-v2"
#     COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_SOURCE_DIR}/test_runner.cmake"
#             --executable "${EXE}"
#             --input "${TEST_INPUT_FILE}"
#             --output "${TEST_OUTPUT_FILE}"
#     COMMAND "${CMAKE_COMMAND}" -E compare_files "${TEST_GOLDEN_FILE}" "${TEST_OUTPUT_FILE}"
# )
# set_tests_properties("${TEST_NAME}" PROPERTIES DEPENDS "matching-engine-v2")
