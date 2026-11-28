cmake_minimum_required(VERSION 3.20)
include("${ISPC_SCRIPT}")
nuparu_ispc_release(Linux x86_64 linux_x64 linux_x64_hash)
nuparu_ispc_release(Linux aarch64 linux_arm linux_arm_hash)
nuparu_ispc_release(Darwin arm64 mac_arm mac_arm_hash)
nuparu_ispc_release(Darwin x86_64 mac_x64 mac_x64_hash)
nuparu_ispc_release(Windows AMD64 win_x64 win_x64_hash)
nuparu_ispc_release(Windows ARM64 win_arm win_arm_hash)
if(NOT linux_x64 STREQUAL "ispc-v1.32.0-linux.tar.gz" OR
   NOT linux_arm STREQUAL "ispc-v1.32.0-linux.aarch64.tar.gz" OR
   NOT mac_arm STREQUAL "ispc-v1.32.0-macOS.universal.tar.gz" OR
   NOT mac_x64 STREQUAL mac_arm OR NOT mac_x64_hash STREQUAL mac_arm_hash OR
   NOT win_x64 STREQUAL "ispc-v1.32.0-windows.zip" OR NOT win_arm STREQUAL win_x64 OR
   NOT win_x64_hash STREQUAL "148d5cd96abe7501c730d5fbd00f1f0c893b96bfeada38d1811c9b6251e86a5c" OR
   NOT win_arm_hash STREQUAL win_x64_hash)
    message(FATAL_ERROR "Unexpected ISPC host release selection")
endif()
file(MAKE_DIRECTORY "${TEST_DIR}")
file(WRITE "${TEST_DIR}/invalid.tar.gz" "not an ISPC archive")
file(WRITE "${TEST_DIR}/invalid-archive-test.cmake"
    "set(CMAKE_HOST_SYSTEM_NAME Linux)\nset(CMAKE_HOST_SYSTEM_PROCESSOR x86_64)\ninclude(\"${ISPC_SCRIPT}\")\nset(NUPARU_ISPC_CACHE_DIR \"${TEST_DIR}/cache\")\nset(NUPARU_ISPC_ARCHIVE \"${TEST_DIR}/invalid.tar.gz\")\nnuparu_resolve_ispc(tool)\n")
execute_process(COMMAND "${CMAKE_COMMAND}" -P "${TEST_DIR}/invalid-archive-test.cmake"
    RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE error)
if(status EQUAL 0 OR NOT error MATCHES "SHA-256 mismatch")
    message(FATAL_ERROR "Invalid ISPC archive was not rejected as expected: ${output}${error}")
endif()
