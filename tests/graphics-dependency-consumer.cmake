cmake_minimum_required(VERSION 3.20)
file(REMOVE_RECURSE "${TEST_DIR}")
file(MAKE_DIRECTORY "${TEST_DIR}/package")
file(COPY "${PACKAGE_DIR}/" DESTINATION "${TEST_DIR}/package")
if(TEST_NAME STREQUAL "ptex")
    file(READ "${TEST_DIR}/package/share/pkgconfig/ptex.pc" ptex_pc)
    if(NOT ptex_pc MATCHES "prefix=\"\\$\\{pcfiledir\\}/../..\"" OR NOT ptex_pc MATCHES "Version: 2\\.5\\.4" OR NOT ptex_pc MATCHES "Libs\\.private: -lz -ldeflate")
        message(FATAL_ERROR "Ptex pkg-config file does not use a relocatable prefix")
    endif()
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${TEST_SOURCE_DIR}" -B "${TEST_DIR}/build"
    -G "${TEST_GENERATOR}" "-DCMAKE_PREFIX_PATH=${TEST_DIR}/package"
    "-DZLIB_INCLUDE_DIR=${TEST_DIR}/package/include" "-DZLIB_LIBRARY=${TEST_DIR}/package/lib/${ZLIB_NAME}"
    "-DEXPECT_CUDA=${EXPECT_CUDA}"
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated ${TEST_NAME} consumer configuration failed")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${TEST_DIR}/build" RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated ${TEST_NAME} consumer build failed")
endif()
if(CMAKE_HOST_WIN32)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E env "PATH=${TEST_DIR}/package/bin;$ENV{PATH}"
        "${TEST_DIR}/build/${TEST_NAME}-consumer${TEST_EXECUTABLE_SUFFIX}" WORKING_DIRECTORY "${TEST_DIR}" RESULT_VARIABLE result)
else()
    execute_process(COMMAND "${CMAKE_COMMAND}" -E env "LD_LIBRARY_PATH=" "LD_PRELOAD=" "DYLD_LIBRARY_PATH=" "DYLD_FALLBACK_LIBRARY_PATH=" "DYLD_INSERT_LIBRARIES="
        "${TEST_DIR}/build/${TEST_NAME}-consumer${TEST_EXECUTABLE_SUFFIX}" WORKING_DIRECTORY "${TEST_DIR}" RESULT_VARIABLE result)
endif()
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated ${TEST_NAME} consumer failed: ${result}")
endif()
