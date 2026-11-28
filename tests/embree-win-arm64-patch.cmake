cmake_minimum_required(VERSION 3.20)
include("${PATCH_SCRIPT}")
file(MAKE_DIRECTORY "${TEST_DIR}/source")
configure_file("${EMBREE_HEADER}" "${TEST_DIR}/sse2neon.h" COPYONLY)
# Exercise the line endings produced by Windows checkouts with autocrlf.
file(READ "${TEST_DIR}/sse2neon.h" windows_header)
string(REPLACE "\r\n" "\n" windows_header "${windows_header}")
string(REPLACE "\n" "\r\n" windows_header "${windows_header}")
file(WRITE "${TEST_DIR}/sse2neon.h" "${windows_header}")
nuparu_patch_embree_win_arm64("${TEST_DIR}/sse2neon.h")
file(SHA256 "${TEST_DIR}/sse2neon.h" first_hash)
nuparu_patch_embree_win_arm64("${TEST_DIR}/sse2neon.h")
file(SHA256 "${TEST_DIR}/sse2neon.h" second_hash)
if(NOT first_hash STREQUAL second_hash)
    message(FATAL_ERROR "Embree patch is not idempotent")
endif()
file(READ "${TEST_DIR}/sse2neon.h" header)
string(FIND "${header}" "FORCE_INLINE int _sse2neon_clz" start)
string(FIND "${header}" "#define SSE2NEON_MIN" end)
if(start EQUAL -1 OR end LESS_EQUAL start)
    message(FATAL_ERROR "Could not extract patched bit-scan helpers")
endif()
math(EXPR length "${end} - ${start}")
string(SUBSTRING "${header}" ${start} ${length} HELPERS)
set(source [=[
#ifndef _MSC_VER
#define _MSC_VER 1
#endif
#define FORCE_INLINE static inline
#define _BitScanForward test_scan_forward
#define _BitScanReverse test_scan_reverse
static bool test_scan_forward(unsigned long *index, unsigned long value) {
    unsigned int bits = (unsigned int) value;
    if (!bits) return false;
    for (unsigned int i = 0; i < 32; ++i) {
        if (bits & (1u << i)) { *index = i; return true; }
    }
    return false;
}
static bool test_scan_reverse(unsigned long *index, unsigned long value) {
    unsigned int bits = (unsigned int) value;
    if (!bits) return false;
    for (int i = 31; i >= 0; --i) {
        if (bits & (1u << i)) { *index = (unsigned long) i; return true; }
    }
    return false;
}
@HELPERS@
int main() {
    return _sse2neon_clz(0) != 32 || _sse2neon_clz(1) != 31 ||
           _sse2neon_clz(0x80000000u) != 0 || _sse2neon_ctz(0) != 32 ||
           _sse2neon_ctz(8) != 3 || _sse2neon_ctz(0x80000000u) != 31 ||
           _sse2neon_ctzll(0) != 64 || _sse2neon_ctzll(8) != 3 ||
           _sse2neon_ctzll(0x100000000ull) != 32 ||
           _sse2neon_ctzll(0x8000000000000000ull) != 63;
}
]=])
string(CONFIGURE "${source}" source @ONLY)
file(WRITE "${TEST_DIR}/source/main.cpp" "${source}")
file(WRITE "${TEST_DIR}/source/CMakeLists.txt"
    "cmake_minimum_required(VERSION 3.20)\nproject(EmbreePatchTest LANGUAGES CXX)\nadd_executable(embree-patch-test main.cpp)\n")
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${TEST_DIR}/source" -B "${TEST_DIR}/build"
    -G "${TEST_GENERATOR}" "-DCMAKE_CXX_COMPILER=${TEST_CXX_COMPILER}"
    -DCMAKE_BUILD_TYPE=Release RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Embree bit-scan test configuration failed")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${TEST_DIR}/build" RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Embree bit-scan test compilation failed")
endif()
execute_process(COMMAND "${TEST_DIR}/build/embree-patch-test${TEST_EXECUTABLE_SUFFIX}"
    RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Embree bit-scan test failed: ${result}")
endif()
