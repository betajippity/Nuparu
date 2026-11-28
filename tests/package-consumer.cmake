cmake_minimum_required(VERSION 3.20)
file(REMOVE_RECURSE "${TEST_DIR}")
file(MAKE_DIRECTORY "${TEST_DIR}/package")
file(COPY "${PACKAGE_DIR}/" DESTINATION "${TEST_DIR}/package")
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${TEST_SOURCE_DIR}" -B "${TEST_DIR}/build"
    -G "${TEST_GENERATOR}" "-DCMAKE_PREFIX_PATH=${TEST_DIR}/package" -DCMAKE_BUILD_TYPE=Release
    -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded
    RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated package consumer configuration failed")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${TEST_DIR}/build" RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated package consumer build failed")
endif()
execute_process(COMMAND "${TEST_DIR}/build/package-consumer${TEST_EXECUTABLE_SUFFIX}" WORKING_DIRECTORY "${TEST_DIR}" RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "Relocated package consumer failed: ${result}")
endif()
