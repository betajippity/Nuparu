cmake_minimum_required(VERSION 3.20)
file(MAKE_DIRECTORY "${TEST_DIR}")
execute_process(COMMAND "${CMAKE_COMMAND}" -S "${FIXTURE_DIR}" -B "${TEST_DIR}/build"
    -G "${TEST_GENERATOR}"
    "-DCMAKE_PROJECT_INCLUDE_BEFORE=${HOOK}"
    -DCMAKE_POLICY_DEFAULT_CMP0091=NEW
    "-DCMAKE_C_FLAGS_RELEASE=/MD /O2 /MD"
    "-DCMAKE_CXX_FLAGS_RELEASE=/MD /O2 /MT"
    RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "ZeroMQ runtime policy fixture failed")
endif()
foreach(case good bad_mixed bad_missing bad_resource_only)
    if(case STREQUAL "good")
        set(flags "/MT /O2")
    elseif(case STREQUAL "bad_mixed")
        set(flags "/MT /MD /O2")
    else()
        set(flags "/O2")
    endif()
    set(resource "{\"file\":\"version.rc\",\"command\":\"rc.exe version.rc\"}")
    if(case STREQUAL "bad_resource_only")
        set(entries "${resource}")
    else()
        set(entries "${resource},{\"file\":\"example.c\",\"command\":\"cl.exe ${flags} example.c\"},{\"file\":\"example.cpp\",\"command\":\"cl.exe ${flags} example.cpp\"}")
    endif()
    file(WRITE "${TEST_DIR}/${case}.json" "[${entries}]")
    execute_process(COMMAND "${CMAKE_COMMAND}" "-DCOMPILE_COMMANDS=${TEST_DIR}/${case}.json" -P "${VERIFY}"
        RESULT_VARIABLE result OUTPUT_QUIET ERROR_QUIET)
    if(case STREQUAL "good" AND NOT result EQUAL 0)
        message(FATAL_ERROR "Valid ZeroMQ /MT command was rejected")
    elseif(NOT case STREQUAL "good" AND result EQUAL 0)
        message(FATAL_ERROR "Invalid ZeroMQ runtime flags were accepted: ${flags}")
    endif()
endforeach()
