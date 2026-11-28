cmake_minimum_required(VERSION 3.20)
file(MAKE_DIRECTORY "${TEST_DIR}/prefix/include/oneapi/tbb" "${TEST_DIR}/prefix/lib" "${TEST_DIR}/source")
file(WRITE "${TEST_DIR}/prefix/include/oneapi/tbb/version.h" "")
file(WRITE "${TEST_DIR}/prefix/lib/tbb12.lib" "")
file(WRITE "${TEST_DIR}/prefix/lib/tbb12.dll" "")
file(WRITE "${TEST_DIR}/source/CMakeLists.txt"
    "cmake_minimum_required(VERSION 3.20)\nproject(TBBAdapterTest NONE)\nset(WIN32 TRUE)\nset(NUPARU_TBB_ROOT \"${TEST_DIR}/prefix\")\ninclude(\"${TBB_CONFIG}\")\nget_target_property(implib TBB::tbb IMPORTED_IMPLIB)\nget_target_property(dll TBB::tbb IMPORTED_LOCATION)\nif(NOT implib STREQUAL \"${TEST_DIR}/prefix/lib/tbb12.lib\" OR NOT dll STREQUAL \"${TEST_DIR}/prefix/lib/tbb12.dll\")\n  message(FATAL_ERROR \"Incorrect Windows TBB import paths\")\nendif()\n")
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${TEST_DIR}/source" -B "${TEST_DIR}/build"
    RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE error)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Windows TBB adapter test failed: ${output}${error}")
endif()
