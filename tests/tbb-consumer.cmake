cmake_minimum_required(VERSION 3.20)
file(REMOVE_RECURSE "${TEST_DIR}")
file(MAKE_DIRECTORY "${TEST_DIR}/package")
file(COPY "${PACKAGE_DIR}/" DESTINATION "${TEST_DIR}/package")
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${TEST_SOURCE_DIR}" -B "${TEST_DIR}/build"
    -G "${TEST_GENERATOR}" "-DTBB_DIR=${TEST_DIR}/package/lib/cmake/TBB"
    -DCMAKE_BUILD_TYPE=Release -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated TBB consumer configuration failed")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${TEST_DIR}/build" RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated TBB consumer build failed")
endif()
if(CMAKE_HOST_WIN32)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E env "PATH=${TEST_DIR}/package/bin;$ENV{PATH}"
        "${TEST_DIR}/build/tbb-consumer${TEST_EXECUTABLE_SUFFIX}" RESULT_VARIABLE result)
else()
    execute_process(COMMAND "${CMAKE_COMMAND}" -E env
        "LD_LIBRARY_PATH=" "LD_PRELOAD=" "DYLD_LIBRARY_PATH=" "DYLD_FALLBACK_LIBRARY_PATH=" "DYLD_INSERT_LIBRARIES="
        "${TEST_DIR}/build/tbb-consumer${TEST_EXECUTABLE_SUFFIX}" RESULT_VARIABLE result)
endif()
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated TBB consumer failed: ${result}")
endif()
