cmake_minimum_required(VERSION 3.20)
project(NuparuDependencies LANGUAGES C CXX)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
include(ExternalProject)
option(NUPARU_BUILD_ALL "Build the complete Takua dependency package" ON)
option(NUPARU_BUILD_EMBREE "Build the experimental native Embree package" OFF)
option(NUPARU_BUILD_TBB "Build and package shared oneTBB" OFF)
option(NUPARU_BUILD_BOOST "Build the Boost subset used by Takua and legacy OpenVDB" OFF)
option(NUPARU_BUILD_PTEX "Build the Ptex pilot" OFF)
option(NUPARU_BUILD_PARTIO "Build the Partio pilot" OFF)
option(NUPARU_BUILD_GLEW "Build static GLEW" OFF)
option(NUPARU_BUILD_CPUINFO "Build static cpuinfo" OFF)
option(NUPARU_BUILD_ZMQ "Build static ZeroMQ and install cppzmq" OFF)
option(NUPARU_BUILD_HEADERS "Package GLM, stb, tinyformat and cereal headers" OFF)
option(NUPARU_BUILD_SOURCES "Package ImGui, imnodes, RMSD and Sobol sources" OFF)
set(NUPARU_GLEW_ARCHIVE "" CACHE FILEPATH "Optional local GLEW 2.2.0 release archive")
option(NUPARU_BUILD_BLOSC "Build static Blosc" OFF)
option(NUPARU_BUILD_OPENVDB "Build OpenVDB and NanoVDB" OFF)
option(NUPARU_NANOVDB_CUDA "Enable CUDA support in the NanoVDB build" OFF)
option(NUPARU_BUILD_OPENSUBDIV "Build the OpenSubdiv pilot" OFF)
if(NUPARU_BUILD_ALL)
    # Normal variables deliberately shadow cached pilot selections. Turning the
    # profile off restores the individual options without rewriting the cache.
    foreach(dependency EMBREE TBB BOOST PTEX PARTIO GLEW CPUINFO ZMQ HEADERS SOURCES BLOSC OPENVDB OPENSUBDIV)
        set(NUPARU_BUILD_${dependency} ON)
    endforeach()
endif()
option(NUPARU_OPENSUBDIV_GPU "Enable the selected OpenSubdiv GPU backends" ON)
set(_nuparu_osd_cuda_default OFF)
if((WIN32 OR CMAKE_SYSTEM_NAME STREQUAL "Linux") AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND
   CMAKE_SYSTEM_PROCESSOR MATCHES "^(AMD64|amd64|x86_64)$")
    set(_nuparu_osd_cuda_default ON)
endif()
option(NUPARU_OPENSUBDIV_CUDA "Build the OpenSubdiv CUDA backend" ${_nuparu_osd_cuda_default})
option(NUPARU_OPENSUBDIV_OPENGL "Build the OpenSubdiv OpenGL backend" ON)
option(NUPARU_OPENSUBDIV_METAL "Build the OpenSubdiv Metal backend on macOS" ${APPLE})
set(NUPARU_OPENSUBDIV_CUDA_ARCHITECTURES "52" CACHE STRING "CUDA architectures for OpenSubdiv")
set(NUPARU_BOOST_LEGACY_OPENVDB_ROOT "" CACHE PATH "Optional legacy Nuparu prefix for testing OpenVDB with packaged Boost")
set(NUPARU_TBB_ROOT "" CACHE PATH "Legacy Nuparu platform prefix supplying TBB")
set(NUPARU_ISPC_EXECUTABLE "" CACHE FILEPATH "Optional override for the ISPC compiler")
set(NUPARU_ISPC_ARCHIVE "" CACHE FILEPATH "Optional local ISPC 1.32.0 release archive")
set(NUPARU_ISPC_CACHE_DIR "${CMAKE_BINARY_DIR}/ispc-cache" CACHE PATH "Cache for downloaded ISPC tools")
option(NUPARU_ISPC_AUTO_DOWNLOAD "Download the pinned ISPC tool when Embree is enabled" ON)
set(NUPARU_EMBREE_CLANG_CL "" CACHE FILEPATH "Windows ARM64 clang-cl executable for Embree")

if(NOT APPLE AND NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT WIN32)
    message(FATAL_ERROR "The Nuparu dependency build supports macOS, Linux and Windows")
endif()
if(CMAKE_CONFIGURATION_TYPES)
    message(FATAL_ERROR "The Nuparu dependency build requires a single-configuration generator such as Ninja")
endif()
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    message(FATAL_ERROR "Set CMAKE_INSTALL_PREFIX to a dedicated Nuparu package directory")
endif()
if(NOT CMAKE_BUILD_TYPE)
    message(FATAL_ERROR "Set CMAKE_BUILD_TYPE explicitly for the Nuparu build")
endif()
if(WIN32)
    if(NOT MSVC OR NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        message(FATAL_ERROR "The Windows Nuparu package requires the MSVC compiler; clang-cl is used separately for ARM64 Embree")
    endif()
    if(NOT CMAKE_BUILD_TYPE STREQUAL "Release")
        message(FATAL_ERROR "The Windows Nuparu pilot currently supports Release builds only")
    endif()
    if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
        message(FATAL_ERROR "The Windows Nuparu pilot supports x86-64 and ARM64 only")
    endif()
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(ARM64|arm64|aarch64)$" AND
       CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^(x64|X64|AMD64|x86_64)$")
        message(FATAL_ERROR "Use an ARM64 native tools prompt for a Windows ARM64 package")
    endif()
endif()
if(APPLE)
    string(REPLACE ";" "|" NUPARU_OSX_ARCHITECTURES "${CMAKE_OSX_ARCHITECTURES}")
endif()

set(NUPARU_JSONCPP_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/deps/jsoncpp")
set(NUPARU_GLFW_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/deps/glfw")
foreach(dependency jsoncpp glfw zlib Imath openexr libdeflate)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/${dependency}/CMakeLists.txt")
        message(FATAL_ERROR "${dependency} submodule is missing. Run: git submodule update --init --recursive")
    endif()
endforeach()
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/zstd/build/cmake/CMakeLists.txt")
    message(FATAL_ERROR "zstd submodule is missing. Run: git submodule update --init --recursive")
endif()
if(NUPARU_BUILD_EMBREE AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/embree/CMakeLists.txt")
    message(FATAL_ERROR "Embree submodule is missing. Run: git submodule update --init --recursive")
endif()
if(NUPARU_BUILD_TBB AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/onetbb/CMakeLists.txt")
    message(FATAL_ERROR "oneTBB submodule is missing. Run: git submodule update --init --recursive")
endif()
if(NUPARU_BUILD_PTEX AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/ptex/CMakeLists.txt")
    message(FATAL_ERROR "Ptex submodule is missing. Run: git submodule update --init --recursive")
endif()
if(NUPARU_BUILD_PARTIO AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/partio/src/lib/Partio.h")
    message(FATAL_ERROR "Partio submodule is missing. Run: git submodule update --init --recursive")
endif()
if(NUPARU_BUILD_HEADERS)
    foreach(header glm/glm/glm.hpp stb/stb_image.h stb/stb_image_write.h tinyformat/tinyformat.h cereal/include/cereal/cereal.hpp)
        if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/${header}")
            message(FATAL_ERROR "Header dependency is missing (${header}). Run: git submodule update --init --recursive")
        endif()
    endforeach()
    find_package(Git REQUIRED)
endif()
if(NUPARU_BUILD_SOURCES)
    foreach(file deps/imgui/imgui.cpp deps/imgui/backends/imgui_impl_osx.mm deps/imnodes/imnodes.cpp
                 src/rmsd/rmsd.c include/rmsd/rmsd.h src/sobol/sobol.cpp include/sobol/sobol.h)
        if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${file}")
            message(FATAL_ERROR "Source dependency is missing (${file}). Run: git submodule update --init --recursive")
        endif()
    endforeach()
    find_package(Git REQUIRED)
endif()
foreach(dependency GLEW CPUINFO ZMQ)
    if(NUPARU_BUILD_${dependency})
        if(dependency STREQUAL "ZMQ")
            set(nuparu_new_sources libzmq cppzmq)
        else()
            string(TOLOWER "${dependency}" nuparu_new_source)
            set(nuparu_new_sources "${nuparu_new_source}")
        endif()
        foreach(source IN LISTS nuparu_new_sources)
            if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/${source}/CMakeLists.txt" AND
               NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/${source}/build/cmake/CMakeLists.txt")
                message(FATAL_ERROR "${source} submodule is missing. Run: git submodule update --init --recursive")
            endif()
        endforeach()
    endif()
endforeach()
if(NUPARU_BUILD_BLOSC AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/blosc/CMakeLists.txt")
    message(FATAL_ERROR "Blosc submodule is missing. Run: git submodule update --init --recursive")
endif()
if(NUPARU_BUILD_OPENVDB)
    if(NOT NUPARU_BUILD_TBB)
        message(FATAL_ERROR "OpenVDB requires NUPARU_BUILD_TBB=ON")
    endif()
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/openvdb/CMakeLists.txt")
        message(FATAL_ERROR "OpenVDB submodule is missing. Run: git submodule update --init --recursive")
    endif()
endif()
if(NUPARU_BUILD_OPENSUBDIV)
    if(NOT NUPARU_BUILD_PTEX OR NOT NUPARU_BUILD_TBB)
        message(FATAL_ERROR "OpenSubdiv requires NUPARU_BUILD_PTEX=ON and NUPARU_BUILD_TBB=ON")
    endif()
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/opensubdiv/CMakeLists.txt")
        message(FATAL_ERROR "OpenSubdiv submodule is missing. Run: git submodule update --init --recursive")
    endif()
endif()
if(NUPARU_BUILD_BOOST)
    foreach(boost_file CMakeLists.txt tools/cmake/include/BoostRoot.cmake libs/headers/CMakeLists.txt libs/filesystem/CMakeLists.txt libs/random/CMakeLists.txt libs/iostreams/CMakeLists.txt)
        if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/boost/${boost_file}")
            message(FATAL_ERROR "Boost sources are incomplete (${boost_file}). Run: git submodule update --init --recursive")
        endif()
    endforeach()
    if(NUPARU_BUILD_OPENVDB)
        foreach(boost_module interprocess container intrusive move)
            if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/boost/libs/${boost_module}/CMakeLists.txt")
                message(FATAL_ERROR "Boost ${boost_module} is required for OpenVDB. Run: git submodule update --init --recursive")
            endif()
        endforeach()
    endif()
endif()

set(NUPARU_STAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/stage")
# zlib's build modifies its source tree; use a build-local copy.
set(nuparu_copied_sources zlib)
if(NUPARU_BUILD_PTEX)
    list(APPEND nuparu_copied_sources ptex)
endif()
if(WIN32 AND NUPARU_BUILD_OPENSUBDIV)
    list(APPEND nuparu_copied_sources opensubdiv)
endif()
foreach(dependency IN LISTS nuparu_copied_sources)
    # A fresh build directory is required when changing either source revision.
    if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/sources/${dependency}/CMakeLists.txt")
        file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/deps/${dependency}/"
            DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/sources/${dependency}"
            PATTERN ".git" EXCLUDE PATTERN "zconf.h.included" EXCLUDE)
    endif()
endforeach()
set(NUPARU_COMMON_ARGS
    -DCMAKE_INSTALL_LIBDIR:STRING=lib
    -DCMAKE_BUILD_TYPE:STRING=${CMAKE_BUILD_TYPE}
    -DBUILD_SHARED_LIBS:BOOL=OFF)
if(WIN32)
    # Several upstream projects set their minimum CMake version below 3.15.
    # Make the runtime-library setting effective before their project() calls.
    list(APPEND NUPARU_COMMON_ARGS -DCMAKE_POLICY_DEFAULT_CMP0091:STRING=NEW
        -DCMAKE_MSVC_RUNTIME_LIBRARY:STRING=MultiThreaded)
    set(nuparu_jsoncpp_windows_args -DJSONCPP_STATIC_WINDOWS_RUNTIME:BOOL=ON)
    set(nuparu_glfw_windows_args -DUSE_MSVC_RUNTIME_LIBRARY_DLL:BOOL=OFF)
    set(nuparu_embree_windows_args -DEMBREE_STATIC_RUNTIME:BOOL=ON)
    set(nuparu_zlib_build_name zlibstatic.lib)
    set(nuparu_zlib_package_name z.lib)
else()
    set(nuparu_zlib_build_name libz.a)
    set(nuparu_zlib_package_name libz.a)
endif()
if(APPLE)
    list(APPEND NUPARU_COMMON_ARGS
        -DCMAKE_OSX_ARCHITECTURES:STRING=${NUPARU_OSX_ARCHITECTURES}
        -DCMAKE_OSX_DEPLOYMENT_TARGET:STRING=${CMAKE_OSX_DEPLOYMENT_TARGET}
        -DCMAKE_OSX_SYSROOT:STRING=${CMAKE_OSX_SYSROOT})
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # Takua's current Linux viewer and link settings use X11.
    set(NUPARU_GLFW_PLATFORM_ARGS -DGLFW_BUILD_X11:BOOL=ON -DGLFW_BUILD_WAYLAND:BOOL=OFF)
endif()

if(NUPARU_BUILD_TBB)
    ExternalProject_Add(nuparu-tbb
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/onetbb"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/tbb
            -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
            -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
            ${NUPARU_COMMON_ARGS} -DBUILD_SHARED_LIBS:BOOL=ON
            -DTBB_TEST:BOOL=OFF -DTBB_EXAMPLES:BOOL=OFF -DTBB_STRICT:BOOL=OFF
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-tbb install-license
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/tbb/share/licenses/onetbb
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE.txt ${NUPARU_STAGE_DIR}/tbb/share/licenses/onetbb/LICENSE.txt
        DEPENDEES install
    )
    set(nuparu_tbb_dependency nuparu-tbb)
endif()

if(NUPARU_BUILD_BOOST)
    set(nuparu_boost_libraries "filesystem|random|iostreams")
    if(NUPARU_BUILD_OPENVDB)
        string(APPEND nuparu_boost_libraries "|interprocess")
    endif()
    ExternalProject_Add(nuparu-boost
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/boost"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/boost
            -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
            ${NUPARU_COMMON_ARGS}
            -DBOOST_INCLUDE_LIBRARIES:STRING=${nuparu_boost_libraries}
            -DBOOST_ENABLE_PYTHON:BOOL=OFF -DBOOST_ENABLE_MPI:BOOL=OFF
            -DBOOST_RANDOM_ENABLE_RANDOM_DEVICE:BOOL=OFF
            -DBOOST_IOSTREAMS_ENABLE_ZLIB:BOOL=OFF -DBOOST_IOSTREAMS_ENABLE_BZIP2:BOOL=OFF
            -DBOOST_IOSTREAMS_ENABLE_LZMA:BOOL=OFF -DBOOST_IOSTREAMS_ENABLE_ZSTD:BOOL=OFF
            -DCMAKE_DISABLE_FIND_PACKAGE_ICU:BOOL=ON
            -DBOOST_INSTALL_LAYOUT:STRING=system -DBUILD_TESTING:BOOL=OFF
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-boost install-license
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/boost/share/licenses/boost
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE_1_0.txt ${NUPARU_STAGE_DIR}/boost/share/licenses/boost/LICENSE_1_0.txt
        DEPENDEES install
    )
    set(nuparu_boost_dependency nuparu-boost)
endif()

ExternalProject_Add(nuparu-jsoncpp
    SOURCE_DIR "${NUPARU_JSONCPP_SOURCE}"
    DOWNLOAD_COMMAND ""
    UPDATE_COMMAND ""
    # Let the nested build detect edits or a changed submodule checkout.
    BUILD_ALWAYS TRUE
    CMAKE_ARGS
        -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/jsoncpp
        -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
        ${NUPARU_COMMON_ARGS}
        -DJSONCPP_WITH_TESTS:BOOL=OFF
        -DJSONCPP_WITH_PKGCONFIG_SUPPORT:BOOL=OFF
        -DJSONCPP_WITH_CMAKE_PACKAGE:BOOL=ON
        ${nuparu_jsoncpp_windows_args}
        -DBUILD_STATIC_LIBS:BOOL=ON
        -DBUILD_OBJECT_LIBS:BOOL=OFF
    LIST_SEPARATOR |
)
ExternalProject_Add_Step(nuparu-jsoncpp install-license
    COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/jsoncpp/share/licenses/jsoncpp
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE ${NUPARU_STAGE_DIR}/jsoncpp/share/licenses/jsoncpp/LICENSE
    DEPENDEES install
)

ExternalProject_Add(nuparu-glfw
    SOURCE_DIR "${NUPARU_GLFW_SOURCE}"
    DOWNLOAD_COMMAND ""
    UPDATE_COMMAND ""
    BUILD_ALWAYS TRUE
    CMAKE_ARGS
        -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/glfw
        -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
        ${NUPARU_COMMON_ARGS}
        -DGLFW_BUILD_EXAMPLES:BOOL=OFF
        -DGLFW_BUILD_TESTS:BOOL=OFF
        -DGLFW_BUILD_DOCS:BOOL=OFF
        -DGLFW_INSTALL:BOOL=ON
        ${nuparu_glfw_windows_args}
        ${NUPARU_GLFW_PLATFORM_ARGS}
    LIST_SEPARATOR |
)
ExternalProject_Add_Step(nuparu-glfw install-license
    COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/glfw/share/licenses/glfw
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE.md ${NUPARU_STAGE_DIR}/glfw/share/licenses/glfw/LICENSE.md
    DEPENDEES install
)

ExternalProject_Add(nuparu-zlib
    SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/sources/zlib"
    DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
    CMAKE_ARGS
        -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/zlib
        -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
        ${NUPARU_COMMON_ARGS}
        -DZLIB_BUILD_EXAMPLES:BOOL=OFF
    BUILD_COMMAND ${CMAKE_COMMAND} --build <BINARY_DIR> --target zlibstatic
    INSTALL_COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/zlib/include ${NUPARU_STAGE_DIR}/zlib/lib ${NUPARU_STAGE_DIR}/zlib/share/licenses/zlib
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/zlib.h <BINARY_DIR>/zconf.h ${NUPARU_STAGE_DIR}/zlib/include
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <BINARY_DIR>/${nuparu_zlib_build_name} ${NUPARU_STAGE_DIR}/zlib/lib/${nuparu_zlib_package_name}
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE ${NUPARU_STAGE_DIR}/zlib/share/licenses/zlib/LICENSE
    LIST_SEPARATOR |
)

ExternalProject_Add(nuparu-zstd
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/zstd"
    SOURCE_SUBDIR build/cmake
    DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
    CMAKE_ARGS
        -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/zstd
        -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
        -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
        ${NUPARU_COMMON_ARGS}
        -DZSTD_BUILD_STATIC:BOOL=ON -DZSTD_BUILD_SHARED:BOOL=OFF
        -DZSTD_BUILD_PROGRAMS:BOOL=OFF -DZSTD_BUILD_TESTS:BOOL=OFF
        -DZSTD_BUILD_CONTRIB:BOOL=OFF
    LIST_SEPARATOR |
)
ExternalProject_Add(nuparu-libdeflate
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/libdeflate"
    DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
    CMAKE_ARGS
        -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/libdeflate
        -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
        ${NUPARU_COMMON_ARGS}
        -DLIBDEFLATE_BUILD_STATIC_LIB:BOOL=ON -DLIBDEFLATE_BUILD_SHARED_LIB:BOOL=OFF
        -DLIBDEFLATE_BUILD_GZIP:BOOL=OFF -DLIBDEFLATE_BUILD_TESTS:BOOL=OFF
    LIST_SEPARATOR |
)
ExternalProject_Add_Step(nuparu-libdeflate install-license
    COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/libdeflate/share/licenses/libdeflate
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/COPYING ${NUPARU_STAGE_DIR}/libdeflate/share/licenses/libdeflate/COPYING
    DEPENDEES install
)
ExternalProject_Add_Step(nuparu-zstd install-license
    COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/zstd/share/licenses/zstd
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE ${NUPARU_STAGE_DIR}/zstd/share/licenses/zstd/LICENSE
    DEPENDEES install
)
if(WIN32)
    set(nuparu_zstd_name "zstd_static.lib")
else()
    set(nuparu_zstd_name "libzstd.a")
endif()
set(nuparu_zstd_archive "${NUPARU_STAGE_DIR}/zstd/lib/${nuparu_zstd_name}")

if(NUPARU_BUILD_BLOSC)
    ExternalProject_Add(nuparu-blosc
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/blosc"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        DEPENDS nuparu-zlib nuparu-zstd
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/blosc
            -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
            ${NUPARU_COMMON_ARGS}
            # Blosc 1.21.6 typedefs bool, which is a keyword in C23. GCC 16
            # defaults to C23, so keep the library in the earlier C dialect.
            -DCMAKE_C_STANDARD:STRING=11 -DCMAKE_C_STANDARD_REQUIRED:BOOL=ON
            -DCMAKE_POLICY_VERSION_MINIMUM:STRING=3.5
            -DBUILD_STATIC:BOOL=ON -DBUILD_SHARED:BOOL=OFF -DBUILD_TESTS:BOOL=OFF
            -DBUILD_FUZZERS:BOOL=OFF -DBUILD_BENCHMARKS:BOOL=OFF
            -DDEACTIVATE_AVX2:BOOL=ON -DDEACTIVATE_SNAPPY:BOOL=ON
            -DPREFER_EXTERNAL_ZLIB:BOOL=ON -DPREFER_EXTERNAL_ZSTD:BOOL=ON
            -DZLIB_INCLUDE_DIR:PATH=${NUPARU_STAGE_DIR}/zlib/include
            -DZLIB_LIBRARY:FILEPATH=${NUPARU_STAGE_DIR}/zlib/lib/${nuparu_zlib_package_name}
            -DZSTD_INCLUDE_DIR:PATH=${NUPARU_STAGE_DIR}/zstd/include
            -DZSTD_LIBRARY:FILEPATH=${nuparu_zstd_archive}
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-blosc install-license
        COMMAND ${CMAKE_COMMAND} "-DBLOSC_CACHE=<BINARY_DIR>/CMakeCache.txt"
            "-DBLOSC_STAGE=${NUPARU_STAGE_DIR}/blosc" "-DSTAGE_DIR=${NUPARU_STAGE_DIR}"
            "-DZLIB_NAME=${nuparu_zlib_package_name}" "-DZSTD_NAME=${nuparu_zstd_name}" "-DSYSTEM_NAME=${CMAKE_SYSTEM_NAME}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/prepare-blosc.cmake"
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/blosc/share/licenses/blosc
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/blosc/lib/cmake/NuparuBlosc
        COMMAND ${CMAKE_COMMAND} -E copy_directory <SOURCE_DIR>/LICENSES ${NUPARU_STAGE_DIR}/blosc/share/licenses/blosc
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE.txt ${NUPARU_STAGE_DIR}/blosc/share/licenses/blosc/LICENSE.txt
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/cmake/licenses/zstd-1.5.6-LICENSE ${NUPARU_STAGE_DIR}/blosc/share/licenses/blosc/ZSTD.txt
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/cmake/NuparuBloscConfig.cmake ${NUPARU_STAGE_DIR}/blosc/lib/cmake/NuparuBlosc/NuparuBloscConfig.cmake
        DEPENDEES install
    )
    set(nuparu_blosc_dependency nuparu-blosc)
endif()

if(NUPARU_BUILD_GLEW)
    if(NUPARU_GLEW_ARCHIVE)
        set(nuparu_glew_url "${NUPARU_GLEW_ARCHIVE}")
    else()
        set(nuparu_glew_url "https://github.com/nigels-com/glew/releases/download/glew-2.2.0/glew-2.2.0.tgz")
    endif()
    ExternalProject_Add(nuparu-glew
        URL "${nuparu_glew_url}"
        URL_HASH SHA256=d4fc82893cfb00109578d0a1a2337fb8ca335b3ceccf97b97e5cc7f08e4353e1
        SOURCE_SUBDIR build/cmake
        UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        CMAKE_ARGS -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/glew
            -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER} ${NUPARU_COMMON_ARGS}
            -DCMAKE_POLICY_VERSION_MINIMUM:STRING=3.5 -DBUILD_UTILS:BOOL=OFF
        BUILD_COMMAND ${CMAKE_COMMAND} --build <BINARY_DIR> --target glew_s
        # Building the generated install target also builds all targets,
        # including the unneeded shared GLEW DLL. Install the static build
        # directly instead.
        INSTALL_COMMAND ${CMAKE_COMMAND} --install <BINARY_DIR> --config ${CMAKE_BUILD_TYPE}
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-glew install-license
        COMMAND ${CMAKE_COMMAND} "-DGLEW_STAGE=${NUPARU_STAGE_DIR}/glew" "-DSYSTEM_NAME=${CMAKE_SYSTEM_NAME}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/prepare-glew.cmake"
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/glew/share/licenses/glew
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/include/GL/eglew.h ${NUPARU_STAGE_DIR}/glew/include/GL/eglew.h
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE.txt ${NUPARU_STAGE_DIR}/glew/share/licenses/glew/LICENSE.txt
        DEPENDEES install
    )
    set(nuparu_glew_dependency nuparu-glew)
endif()

if(NUPARU_BUILD_CPUINFO)
    ExternalProject_Add(nuparu-cpuinfo
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/cpuinfo"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        CMAKE_ARGS -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/cpuinfo
            -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER} ${NUPARU_COMMON_ARGS}
            -DCMAKE_POLICY_VERSION_MINIMUM:STRING=3.5
            -DCPUINFO_LIBRARY_TYPE:STRING=static -DCPUINFO_BUILD_TOOLS:BOOL=OFF
            -DCPUINFO_BUILD_UNIT_TESTS:BOOL=OFF -DCPUINFO_BUILD_MOCK_TESTS:BOOL=OFF
            -DCPUINFO_BUILD_BENCHMARKS:BOOL=OFF
        BUILD_COMMAND ${CMAKE_COMMAND} --build <BINARY_DIR> --target cpuinfo
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-cpuinfo install-adapter
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/cpuinfo/include/cpuinfo ${NUPARU_STAGE_DIR}/cpuinfo/share/licenses/cpuinfo
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/include/cpuinfo.h ${NUPARU_STAGE_DIR}/cpuinfo/include/cpuinfo/cpuinfo.h
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE ${NUPARU_STAGE_DIR}/cpuinfo/share/licenses/cpuinfo/LICENSE
        DEPENDEES install
    )
    set(nuparu_cpuinfo_dependency nuparu-cpuinfo)
endif()

if(NUPARU_BUILD_ZMQ)
    set(nuparu_zmq_runtime_args)
    if(WIN32)
        list(APPEND nuparu_zmq_runtime_args
            "-DCMAKE_PROJECT_INCLUDE_BEFORE:FILEPATH=${CMAKE_CURRENT_SOURCE_DIR}/cmake/ZeroMQMSVCRuntime.cmake"
            -DCMAKE_EXPORT_COMPILE_COMMANDS:BOOL=ON)
    endif()
    ExternalProject_Add(nuparu-zmq
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/libzmq"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        CMAKE_ARGS -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/zmq
            -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
            -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER} ${NUPARU_COMMON_ARGS}
            -DCMAKE_POLICY_VERSION_MINIMUM:STRING=3.5 ${nuparu_zmq_runtime_args}
            -DBUILD_SHARED:BOOL=OFF -DBUILD_STATIC:BOOL=ON
            -DENABLE_DRAFTS:BOOL=ON -DENABLE_WS:BOOL=OFF -DWITH_TLS:BOOL=OFF
            -DWITH_LIBBSD:BOOL=OFF -DENABLE_CURVE:BOOL=OFF -DWITH_LIBSODIUM:BOOL=OFF
            -DBUILD_TESTS:BOOL=OFF -DZMQ_BUILD_TESTS:BOOL=OFF -DWITH_DOCS:BOOL=OFF
            -DWITH_PERF_TOOL:BOOL=OFF -DENABLE_CPACK:BOOL=OFF
            -DZEROMQ_CMAKECONFIG_INSTALL_DIR:STRING=lib/cmake/ZeroMQ
        LIST_SEPARATOR |
    )
    if(WIN32)
        ExternalProject_Add_Step(nuparu-zmq verify-msvc-runtime
            COMMAND ${CMAKE_COMMAND} "-DCOMPILE_COMMANDS=<BINARY_DIR>/compile_commands.json"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/verify-zmq-msvc-runtime.cmake"
            DEPENDEES configure DEPENDERS build ALWAYS TRUE
        )
    endif()
    ExternalProject_Add_Step(nuparu-zmq install-bindings
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/zmq/share/licenses/libzmq ${NUPARU_STAGE_DIR}/zmq/share/licenses/cppzmq
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/deps/cppzmq/zmq.hpp ${CMAKE_CURRENT_SOURCE_DIR}/deps/cppzmq/zmq_addon.hpp ${NUPARU_STAGE_DIR}/zmq/include
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE ${NUPARU_STAGE_DIR}/zmq/share/licenses/libzmq/LICENSE
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/deps/cppzmq/LICENSE ${NUPARU_STAGE_DIR}/zmq/share/licenses/cppzmq/LICENSE
        DEPENDEES install
    )
    set(nuparu_zmq_dependency nuparu-zmq)
endif()

if(NUPARU_BUILD_PARTIO)
    ExternalProject_Add(nuparu-partio
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/cmake/partio"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        DEPENDS nuparu-zlib
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/partio
            -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
            ${NUPARU_COMMON_ARGS}
            -DPARTIO_SOURCE:PATH=${CMAKE_CURRENT_SOURCE_DIR}/deps/partio
            -DZLIB_INCLUDE_DIR:PATH=${NUPARU_STAGE_DIR}/zlib/include
            -DZLIB_LIBRARY:FILEPATH=${NUPARU_STAGE_DIR}/zlib/lib/${nuparu_zlib_package_name}
        LIST_SEPARATOR |
    )
    set(nuparu_partio_dependency nuparu-partio)
endif()

if(NUPARU_BUILD_PTEX)
    ExternalProject_Add(nuparu-ptex
        SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/sources/ptex"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        DEPENDS nuparu-zlib nuparu-libdeflate
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/ptex
            -DCMAKE_INSTALL_INCLUDEDIR:STRING=include/ptex
            -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
            ${NUPARU_COMMON_ARGS}
            -DCMAKE_CXX_STANDARD:STRING=17 -DPTEX_VER:STRING=v2.5.4
            -DPTEX_SHA:STRING=4278749 -DPTEX_BUILD_STATIC_LIBS:BOOL=ON
            -DPTEX_BUILD_SHARED_LIBS:BOOL=OFF -DPTEX_BUILD_DOCS:BOOL=OFF
            -Dlibdeflate_DIR:PATH=${NUPARU_STAGE_DIR}/libdeflate/lib/cmake/libdeflate
            -DZLIB_INCLUDE_DIR:PATH=${NUPARU_STAGE_DIR}/zlib/include
            -DZLIB_LIBRARY:FILEPATH=${NUPARU_STAGE_DIR}/zlib/lib/${nuparu_zlib_package_name}
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-ptex install-license
        COMMAND ${CMAKE_COMMAND} "-DPTEX_ROOT=${NUPARU_STAGE_DIR}/ptex" "-DPTEX_CACHE=<BINARY_DIR>/CMakeCache.txt"
            "-DEXPECTED_ZLIB_INCLUDE=${NUPARU_STAGE_DIR}/zlib/include"
            "-DEXPECTED_ZLIB_LIBRARY=${NUPARU_STAGE_DIR}/zlib/lib/${nuparu_zlib_package_name}"
            "-DEXPECTED_LIBDEFLATE_DIR=${NUPARU_STAGE_DIR}/libdeflate/lib/cmake/libdeflate"
            "-DPTEX_SYSTEM_NAME=${CMAKE_SYSTEM_NAME}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/prepare-ptex.cmake"
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/ptex/share/licenses/ptex
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE ${NUPARU_STAGE_DIR}/ptex/share/licenses/ptex/LICENSE
        DEPENDEES install
    )
    set(nuparu_ptex_dependency nuparu-ptex)
endif()

if(NUPARU_BUILD_OPENSUBDIV)
    if(WIN32)
        set(nuparu_ptex_library "${NUPARU_STAGE_DIR}/ptex/lib/Ptex.lib")
    else()
        set(nuparu_ptex_library "${NUPARU_STAGE_DIR}/ptex/lib/libPtex.a")
    endif()
    foreach(backend CUDA OPENGL METAL)
        if(NUPARU_OPENSUBDIV_GPU AND NUPARU_OPENSUBDIV_${backend})
            set(nuparu_osd_${backend} ON)
            set(nuparu_osd_no_${backend} OFF)
        else()
            set(nuparu_osd_${backend} OFF)
            set(nuparu_osd_no_${backend} ON)
        endif()
    endforeach()
    if(nuparu_osd_METAL AND NOT APPLE)
        message(FATAL_ERROR "The OpenSubdiv Metal backend requires macOS")
    endif()
    if(nuparu_osd_CUDA AND NOT NUPARU_OPENSUBDIV_CUDA_ARCHITECTURES)
        message(FATAL_ERROR "Set NUPARU_OPENSUBDIV_CUDA_ARCHITECTURES when enabling CUDA")
    endif()
    string(REPLACE ";" "|" nuparu_cuda_architectures "${NUPARU_OPENSUBDIV_CUDA_ARCHITECTURES}")
    set(nuparu_osd_cuda_args)
    if(nuparu_osd_CUDA)
        list(APPEND nuparu_osd_cuda_args -DCMAKE_CUDA_ARCHITECTURES:STRING=${nuparu_cuda_architectures})
        foreach(variable CMAKE_CUDA_COMPILER CMAKE_CUDA_HOST_COMPILER CUDAToolkit_ROOT)
            if(DEFINED ${variable} AND NOT "${${variable}}" STREQUAL "")
                if(variable STREQUAL "CUDAToolkit_ROOT")
                    set(nuparu_cuda_variable_type PATH)
                else()
                    set(nuparu_cuda_variable_type FILEPATH)
                endif()
                list(APPEND nuparu_osd_cuda_args "-D${variable}:${nuparu_cuda_variable_type}=${${variable}}")
            endif()
        endforeach()
        if(DEFINED CMAKE_CUDA_FLAGS AND NOT CMAKE_CUDA_FLAGS STREQUAL "")
            list(APPEND nuparu_osd_cuda_args "-DCMAKE_CUDA_FLAGS:STRING=${CMAKE_CUDA_FLAGS}")
        endif()
    endif()
    if(WIN32)
        # Keep OpenSubdiv's static CRT branch, but remove its unqualified /MT
        # options from a build-local source copy. CMake selects /MT itself and
        # forwards it correctly through nvcc; the OFF branch suppresses libcmt.
        include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/PatchOpenSubdivWindows.cmake")
        set(nuparu_osd_source "${CMAKE_CURRENT_BINARY_DIR}/sources/opensubdiv")
        nuparu_patch_opensubdiv_windows("${nuparu_osd_source}/CMakeLists.txt")
        set(nuparu_osd_windows_args -DMSVC_STATIC_CRT:BOOL=ON)
    else()
        set(nuparu_osd_source "${CMAKE_CURRENT_SOURCE_DIR}/deps/opensubdiv")
    endif()
    ExternalProject_Add(nuparu-opensubdiv
        SOURCE_DIR "${nuparu_osd_source}"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        DEPENDS nuparu-ptex nuparu-tbb
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/opensubdiv
            -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
            -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
            ${NUPARU_COMMON_ARGS} -DCMAKE_CXX_STANDARD:STRING=17
            -DTBB_DIR:PATH=${NUPARU_STAGE_DIR}/tbb/lib/cmake/TBB
            -DPTEX_INCLUDE_DIR:PATH=${NUPARU_STAGE_DIR}/ptex/include/ptex
            -DPTEX_LIBRARY:FILEPATH=${nuparu_ptex_library}
            -DZLIB_INCLUDE_DIR:PATH=${NUPARU_STAGE_DIR}/zlib/include
            -DZLIB_LIBRARY:FILEPATH=${NUPARU_STAGE_DIR}/zlib/lib/${nuparu_zlib_package_name}
            -DNO_PTEX:BOOL=OFF -DNO_TBB:BOOL=OFF
            -DNO_CUDA:BOOL=${nuparu_osd_no_CUDA} ${nuparu_osd_cuda_args}
            -DNO_OPENGL:BOOL=${nuparu_osd_no_OPENGL} -DNO_METAL:BOOL=${nuparu_osd_no_METAL}
            -DNO_EXAMPLES:BOOL=ON -DNO_TUTORIALS:BOOL=ON -DNO_REGRESSION:BOOL=ON
            -DNO_TESTS:BOOL=ON -DNO_DOC:BOOL=ON -DNO_OMP:BOOL=ON
            -DNO_OPENCL:BOOL=ON -DNO_DX:BOOL=ON -DNO_GLFW:BOOL=ON
            -DNO_MACOS_FRAMEWORK:BOOL=ON ${nuparu_osd_windows_args}
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-opensubdiv verify-and-license
        COMMAND ${CMAKE_COMMAND}
            "-DOSD_ROOT=${NUPARU_STAGE_DIR}/opensubdiv" "-DOSD_CACHE=<BINARY_DIR>/CMakeCache.txt"
            "-DEXPECTED_TBB_DIR=${NUPARU_STAGE_DIR}/tbb/lib/cmake/TBB"
            "-DEXPECTED_PTEX_DIR=${NUPARU_STAGE_DIR}/ptex/include/ptex"
            "-DEXPECTED_PTEX_LIBRARY=${nuparu_ptex_library}"
            "-DEXPECT_OPENGL=${nuparu_osd_OPENGL}"
            "-DEXPECT_CUDA=${nuparu_osd_CUDA}" "-DEXPECT_METAL=${nuparu_osd_METAL}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/verify-opensubdiv.cmake"
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/opensubdiv/share/licenses/opensubdiv
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE.txt <SOURCE_DIR>/NOTICE.txt ${NUPARU_STAGE_DIR}/opensubdiv/share/licenses/opensubdiv
        DEPENDEES install
    )
    set(nuparu_osd_dependency nuparu-opensubdiv)
endif()

ExternalProject_Add(nuparu-Imath
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/Imath"
    DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
    CMAKE_ARGS
        -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/Imath
        -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
        ${NUPARU_COMMON_ARGS}
        -DBUILD_TESTING:BOOL=OFF -DPYTHON:BOOL=OFF
        -DIMATH_LIB_SUFFIX:STRING= -DIMATH_INSTALL_PKG_CONFIG:BOOL=OFF
    LIST_SEPARATOR |
)
ExternalProject_Add_Step(nuparu-Imath install-license
    COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/Imath/share/licenses/Imath
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE.md ${NUPARU_STAGE_DIR}/Imath/share/licenses/Imath/LICENSE.md
    DEPENDEES install
)

ExternalProject_Add(nuparu-openexr
    SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/openexr"
    DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
    DEPENDS nuparu-Imath nuparu-zlib nuparu-zstd nuparu-libdeflate
    CMAKE_ARGS
        -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/openexr
        -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
        -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
        ${NUPARU_COMMON_ARGS}
        -DImath_DIR:PATH=${NUPARU_STAGE_DIR}/Imath/lib/cmake/Imath
        -DCMAKE_DISABLE_FIND_PACKAGE_Imath:BOOL=OFF
        -DOPENEXR_FORCE_INTERNAL_DEFLATE:BOOL=OFF
        -Dlibdeflate_DIR:PATH=${NUPARU_STAGE_DIR}/libdeflate/lib/cmake/libdeflate
        -DOPENEXR_FORCE_INTERNAL_OPENJPH:BOOL=ON
        -Dzstd_DIR:PATH=${NUPARU_STAGE_DIR}/zstd/lib/cmake/zstd
        -DOPENEXR_FORCE_INTERNAL_ZSTD:BOOL=OFF
        -DBUILD_TESTING:BOOL=OFF -DOPENEXR_BUILD_TOOLS:BOOL=OFF
        -DOPENEXR_BUILD_EXAMPLES:BOOL=OFF -DOPENEXR_INSTALL_PKG_CONFIG:BOOL=OFF
        -DOPENEXR_LIB_SUFFIX:STRING=
    LIST_SEPARATOR |
)
ExternalProject_Add_Step(nuparu-openexr verify-imath
    COMMAND ${CMAKE_COMMAND}
        "-DOPENEXR_CACHE=<BINARY_DIR>/CMakeCache.txt"
        "-DEXPECTED_IMATH_DIR=${NUPARU_STAGE_DIR}/Imath/lib/cmake/Imath"
        "-DEXPECTED_LIBDEFLATE_DIR=${NUPARU_STAGE_DIR}/libdeflate/lib/cmake/libdeflate"
        "-DEXPECTED_ZSTD_DIR=${NUPARU_STAGE_DIR}/zstd/lib/cmake/zstd"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/verify-imath.cmake"
    DEPENDEES configure
    DEPENDERS build
)
ExternalProject_Add_Step(nuparu-openexr install-license
    COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/openexr/share/licenses/openexr
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE.md ${NUPARU_STAGE_DIR}/openexr/share/licenses/openexr/LICENSE.md
    COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/openexr/share/licenses/openjph
    COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/external/OpenJPH/LICENSE ${NUPARU_STAGE_DIR}/openexr/share/licenses/openjph/LICENSE
    DEPENDEES install
)

if(NUPARU_BUILD_EMBREE)
    if(CMAKE_CROSSCOMPILING)
        message(FATAL_ERROR "The Embree pilot currently requires a native build")
    endif()
    if(APPLE AND CMAKE_OSX_ARCHITECTURES)
        list(LENGTH CMAKE_OSX_ARCHITECTURES architecture_count)
        if(NOT architecture_count EQUAL 1)
            message(FATAL_ERROR "The Embree pilot requires one macOS architecture per build; universal assembly is not implemented")
        endif()
        set(embree_arch "${CMAKE_OSX_ARCHITECTURES}")
    elseif(WIN32 AND CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^(ARM64|arm64)$")
        set(embree_arch ARM64)
        if(NOT CMAKE_SYSTEM_PROCESSOR STREQUAL "ARM64")
            message(FATAL_ERROR "Windows ARM64 Embree requires an ARM64 native developer environment (CMAKE_SYSTEM_PROCESSOR must be ARM64)")
        endif()
    else()
        set(embree_arch "${CMAKE_SYSTEM_PROCESSOR}")
    endif()
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbreeISA.cmake")
    nuparu_embree_isa("${embree_arch}" "${APPLE}" "${WIN32}" embree_isa_args)
    if(NUPARU_BUILD_TBB)
        set(embree_tbb_version_header "${CMAKE_CURRENT_SOURCE_DIR}/deps/onetbb/include/oneapi/tbb/version.h")
        set(embree_tbb_dir "${NUPARU_STAGE_DIR}/tbb/lib/cmake/TBB")
        set(embree_tbb_kind package)
    elseif(NOT NUPARU_TBB_ROOT OR NOT EXISTS "${NUPARU_TBB_ROOT}/include/oneapi/tbb/version.h")
        message(FATAL_ERROR "Set NUPARU_TBB_ROOT to the legacy Nuparu platform prefix containing TBB")
    else()
        set(embree_tbb_version_header "${NUPARU_TBB_ROOT}/include/oneapi/tbb/version.h")
        set(embree_tbb_dir "${CMAKE_CURRENT_SOURCE_DIR}/cmake/NuparuTBB")
        set(embree_tbb_kind legacy)
    endif()
    if(NUPARU_ISPC_EXECUTABLE)
        set(nuparu_ispc_executable "${NUPARU_ISPC_EXECUTABLE}")
    else()
        include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/ISPC.cmake")
        nuparu_resolve_ispc(nuparu_ispc_executable)
    endif()
    if(NOT EXISTS "${nuparu_ispc_executable}")
        message(FATAL_ERROR "ISPC executable does not exist: ${nuparu_ispc_executable}")
    endif()
    execute_process(COMMAND "${nuparu_ispc_executable}" --version
        RESULT_VARIABLE ispc_result OUTPUT_VARIABLE ispc_version_output ERROR_VARIABLE ispc_error)
    if(NOT ispc_result EQUAL 0)
        message(FATAL_ERROR "Cannot run ISPC ${nuparu_ispc_executable}: ${ispc_error}")
    endif()
    string(REGEX MATCH "[0-9]+\\.[0-9]+\\.[0-9]+" ispc_version "${ispc_version_output}")
    if(NOT ispc_version)
        message(FATAL_ERROR "Could not determine ISPC version from: ${ispc_version_output}")
    endif()
    if(NOT NUPARU_ISPC_EXECUTABLE AND NOT ispc_version VERSION_EQUAL "1.32.0")
        message(FATAL_ERROR "Expected downloaded ISPC 1.32.0, found ${ispc_version}")
    endif()
    foreach(part MAJOR MINOR PATCH)
        file(STRINGS "${embree_tbb_version_header}" tbb_version_line
            REGEX "^#define TBB_VERSION_${part} +[0-9]+")
        string(REGEX REPLACE ".* +([0-9]+).*" "\\1" tbb_version_${part} "${tbb_version_line}")
    endforeach()
    set(embree_tbb_version "${tbb_version_MAJOR}.${tbb_version_MINOR}.${tbb_version_PATCH}")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/NuparuTBBExpected.cmake"
        "set(NUPARU_EMBREE_TBB_VERSION \"${embree_tbb_version}\")\nset(NUPARU_EMBREE_ISPC_VERSION \"${ispc_version}\")\nset(NUPARU_EMBREE_TBB_KIND \"${embree_tbb_kind}\")\n")
    message(STATUS "Embree pilot: ${embree_arch}, ISPC ${ispc_version}, ${embree_tbb_kind} TBB ${embree_tbb_version}")
    if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/sources/embree/CMakeLists.txt")
        file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/deps/embree/"
            DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/sources/embree" PATTERN ".git" EXCLUDE)
    endif()
    if(NUPARU_BUILD_TBB)
        # Upstream's dependency lookup otherwise requires tbbmalloc_proxy,
        # which oneTBB does not build on Windows ARM64.
        set(embree_config_template "${CMAKE_CURRENT_BINARY_DIR}/sources/embree/common/cmake/embree-config.cmake")
        file(READ "${embree_config_template}" embree_config_contents)
        string(REPLACE "FIND_DEPENDENCY(TBB)" "FIND_DEPENDENCY(TBB COMPONENTS tbb)" patched_embree_config "${embree_config_contents}")
        if(NOT patched_embree_config MATCHES "FIND_DEPENDENCY\\(TBB COMPONENTS tbb\\)")
            message(FATAL_ERROR "Cannot patch Embree's TBB dependency; check the Embree revision")
        endif()
        if(NOT patched_embree_config STREQUAL embree_config_contents)
            file(WRITE "${embree_config_template}" "${patched_embree_config}")
        endif()
    endif()
    set(embree_compiler_args
        -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
        -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER})
    if(WIN32 AND embree_arch STREQUAL "ARM64")
        if(NUPARU_EMBREE_CLANG_CL)
            set(embree_clang_cl "${NUPARU_EMBREE_CLANG_CL}")
        else()
            find_program(embree_clang_cl NAMES clang-cl REQUIRED)
        endif()
        set(embree_compiler_args
            -DCMAKE_C_COMPILER:FILEPATH=${embree_clang_cl}
            -DCMAKE_CXX_COMPILER:FILEPATH=${embree_clang_cl}
            -DCMAKE_C_FLAGS_INIT:STRING=--target=arm64-pc-windows-msvc
            -DCMAKE_CXX_FLAGS_INIT:STRING=--target=arm64-pc-windows-msvc)
        # Embree detects ARM64 but its ISPC helper only matches lowercase names.
        # Patch the build-local source copy, leaving the submodule untouched.
        set(ispc_cmake "${CMAKE_CURRENT_BINARY_DIR}/sources/embree/common/cmake/ispc.cmake")
        file(READ "${ispc_cmake}" ispc_cmake_contents)
        string(REPLACE "MATCHES \"arm64|aarch64\"" "MATCHES \"arm64|aarch64|ARM64\"" patched_ispc_cmake "${ispc_cmake_contents}")
        if(NOT patched_ispc_cmake MATCHES "arm64\\|aarch64\\|ARM64")
            message(FATAL_ERROR "Cannot patch Embree's ISPC architecture detection; check the Embree revision")
        endif()
        if(NOT patched_ispc_cmake STREQUAL ispc_cmake_contents)
            file(WRITE "${ispc_cmake}" "${patched_ispc_cmake}")
        endif()
        include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/PatchEmbreeWinArm64.cmake")
        nuparu_patch_embree_win_arm64("${CMAKE_CURRENT_BINARY_DIR}/sources/embree/common/simd/arm/sse2neon.h")
    endif()
    ExternalProject_Add(nuparu-embree
        SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/sources/embree"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        DEPENDS ${nuparu_tbb_dependency}
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/embree
            ${embree_compiler_args}
            ${NUPARU_COMMON_ARGS}
            -DEMBREE_STATIC_LIB:BOOL=ON -DEMBREE_TUTORIALS:BOOL=OFF ${nuparu_embree_windows_args}
            -DEMBREE_SYCL_SUPPORT:BOOL=OFF -DEMBREE_ISPC_SUPPORT:BOOL=ON
            -DEMBREE_ISPC_EXECUTABLE:FILEPATH=${nuparu_ispc_executable}
            -DEMBREE_MAX_INSTANCE_LEVEL_COUNT:STRING=16 -DEMBREE_MAX_ISA:STRING=NONE
            ${embree_isa_args}
            -DEMBREE_TASKING_SYSTEM:STRING=TBB -DEMBREE_INSTALL_DEPENDENCIES:BOOL=OFF
            -DNUPARU_TBB_ROOT:PATH=${NUPARU_TBB_ROOT}
            -DTBB_DIR:PATH=${embree_tbb_dir}
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-embree install-adapter
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/embree/lib/cmake/NuparuTBB ${NUPARU_STAGE_DIR}/embree/share/licenses/embree
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/cmake/NuparuTBB/TBBConfig.cmake ${CMAKE_CURRENT_SOURCE_DIR}/cmake/NuparuTBB/TBBConfigVersion.cmake ${NUPARU_STAGE_DIR}/embree/lib/cmake/NuparuTBB
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_BINARY_DIR}/NuparuTBBExpected.cmake ${NUPARU_STAGE_DIR}/embree/lib/cmake/NuparuTBB/NuparuTBBExpected.cmake
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE.txt ${NUPARU_STAGE_DIR}/embree/share/licenses/embree/LICENSE.txt
        DEPENDEES install
    )
    set(nuparu_embree_dependency nuparu-embree)
endif()

if(NUPARU_BUILD_OPENVDB)
    set(nuparu_nanovdb_cuda_args)
    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/cmake/NuparuVDBConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/NuparuVDBConfig.cmake" @ONLY)
    if(WIN32)
        set(nuparu_blosc_archive "${NUPARU_STAGE_DIR}/blosc/lib/libblosc.lib")
    else()
        set(nuparu_blosc_archive "${NUPARU_STAGE_DIR}/blosc/lib/libblosc.a")
    endif()
    if(NUPARU_NANOVDB_CUDA)
        foreach(variable CMAKE_CUDA_COMPILER CMAKE_CUDA_HOST_COMPILER CUDAToolkit_ROOT CMAKE_CUDA_ARCHITECTURES CMAKE_CUDA_FLAGS)
            if(DEFINED ${variable} AND NOT "${${variable}}" STREQUAL "")
                string(REPLACE ";" "|" nuparu_cuda_value "${${variable}}")
                list(APPEND nuparu_nanovdb_cuda_args "-D${variable}:STRING=${nuparu_cuda_value}")
            endif()
        endforeach()
    endif()
    ExternalProject_Add(nuparu-openvdb
        SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/deps/openvdb"
        DOWNLOAD_COMMAND "" UPDATE_COMMAND "" BUILD_ALWAYS TRUE
        DEPENDS nuparu-zlib nuparu-zstd nuparu-Imath nuparu-tbb
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX:PATH=${NUPARU_STAGE_DIR}/openvdb
            -DCMAKE_C_COMPILER:FILEPATH=${CMAKE_C_COMPILER}
            -DCMAKE_CXX_COMPILER:FILEPATH=${CMAKE_CXX_COMPILER}
            ${NUPARU_COMMON_ARGS}
            -DCMAKE_CXX_STANDARD:STRING=17
            -DBoost_DIR:PATH=${NUPARU_STAGE_DIR}/boost/lib/cmake/Boost-1.92.0
            -DTBB_DIR:PATH=${NUPARU_STAGE_DIR}/tbb/lib/cmake/TBB
            -DTBB_ROOT:PATH=${NUPARU_STAGE_DIR}/tbb
            -DImath_DIR:PATH=${NUPARU_STAGE_DIR}/Imath/lib/cmake/Imath
            -DBlosc_ROOT:PATH=${NUPARU_STAGE_DIR}/blosc
            -DBlosc_LIBRARY_RELEASE:FILEPATH=${nuparu_blosc_archive}
            -DZLIB_INCLUDE_DIR:PATH=${NUPARU_STAGE_DIR}/zlib/include
            -DZLIB_LIBRARY:FILEPATH=${NUPARU_STAGE_DIR}/zlib/lib/${nuparu_zlib_package_name}
            -DZstd_ROOT:PATH=${NUPARU_STAGE_DIR}/zstd
            -Dzstd_DIR:PATH=${NUPARU_STAGE_DIR}/zstd/lib/cmake/zstd
            -DUSE_PKGCONFIG:BOOL=OFF -DUSE_STATIC_DEPENDENCIES:BOOL=OFF
            -DBLOSC_USE_STATIC_LIBS:BOOL=ON -DBoost_USE_STATIC_LIBS:BOOL=ON
            -DOPENVDB_CORE_SHARED:BOOL=OFF -DOPENVDB_CORE_STATIC:BOOL=ON
            -DOPENVDB_BUILD_BINARIES:BOOL=OFF -DOPENVDB_BUILD_UNITTESTS:BOOL=OFF
            -DOPENVDB_BUILD_PYTHON_MODULE:BOOL=OFF -DOPENVDB_INSTALL_CMAKE_MODULES:BOOL=OFF
            -DOPENVDB_BUILD_NANOVDB:BOOL=ON -DNANOVDB_BUILD_TOOLS:BOOL=OFF
            -DNANOVDB_BUILD_EXAMPLES:BOOL=OFF -DNANOVDB_BUILD_UNITTESTS:BOOL=OFF
            -DNANOVDB_USE_CUDA:BOOL=${NUPARU_NANOVDB_CUDA} ${nuparu_nanovdb_cuda_args}
            -DUSE_EXPLICIT_INSTANTIATION:BOOL=OFF
            -DUSE_ZSTD:BOOL=ON -DUSE_ZLIB:BOOL=ON -DUSE_IMATH_HALF:BOOL=ON
            -DUSE_EXR:BOOL=OFF -DUSE_CCACHE:BOOL=OFF -DOPENVDB_ENABLE_UNINSTALL:BOOL=OFF
        LIST_SEPARATOR |
    )
    ExternalProject_Add_Step(nuparu-openvdb install-license
        COMMAND ${CMAKE_COMMAND} "-DVDB_CACHE=<BINARY_DIR>/CMakeCache.txt" "-DSTAGE_DIR=${NUPARU_STAGE_DIR}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/verify-openvdb.cmake"
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/openvdb/share/licenses/openvdb
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/openvdb/share/licenses/openvdb-blosc
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/ext/blosc/openvdb/ext/blosc/LICENSE.txt ${NUPARU_STAGE_DIR}/openvdb/share/licenses/openvdb-blosc/LICENSE.txt
        COMMAND ${CMAKE_COMMAND} -E copy_directory <SOURCE_DIR>/ext/blosc/openvdb/ext/blosc/LICENSES ${NUPARU_STAGE_DIR}/openvdb/share/licenses/openvdb-blosc
        COMMAND ${CMAKE_COMMAND} -E make_directory ${NUPARU_STAGE_DIR}/openvdb/lib/cmake/NuparuVDB
        COMMAND ${CMAKE_COMMAND} -E copy_if_different <SOURCE_DIR>/LICENSE ${NUPARU_STAGE_DIR}/openvdb/share/licenses/openvdb/LICENSE
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_BINARY_DIR}/NuparuVDBConfig.cmake ${NUPARU_STAGE_DIR}/openvdb/lib/cmake/NuparuVDB/NuparuVDBConfig.cmake
        DEPENDEES install
    )
    set(nuparu_openvdb_dependency nuparu-openvdb)
endif()

if(NUPARU_BUILD_SOURCES)
    add_custom_target(nuparu-sources
        COMMAND ${CMAKE_COMMAND} "-DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}"
            "-DSOURCE_STAGE=${NUPARU_STAGE_DIR}/sources" "-DGIT_EXECUTABLE=${GIT_EXECUTABLE}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/prepare-sources.cmake"
        VERBATIM)
    set(nuparu_sources_dependency nuparu-sources)
endif()

if(NUPARU_BUILD_HEADERS)
    add_custom_target(nuparu-headers
        COMMAND ${CMAKE_COMMAND} "-DSOURCE_ROOT=${CMAKE_CURRENT_SOURCE_DIR}"
            "-DHEADER_STAGE=${NUPARU_STAGE_DIR}/headers" "-DGIT_EXECUTABLE=${GIT_EXECUTABLE}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/prepare-headers.cmake"
        VERBATIM)
    set(nuparu_headers_dependency nuparu-headers)
endif()

add_custom_target(nuparu-package ALL
    COMMAND ${CMAKE_COMMAND}
        "-DNUPARU_STAGE_DIR=${NUPARU_STAGE_DIR}"
        "-DNUPARU_PACKAGE_DIR=${CMAKE_INSTALL_PREFIX}"
        "-DNUPARU_INCLUDE_EMBREE=${NUPARU_BUILD_EMBREE}"
        "-DNUPARU_INCLUDE_TBB=${NUPARU_BUILD_TBB}"
        "-DNUPARU_INCLUDE_BOOST=${NUPARU_BUILD_BOOST}"
        "-DNUPARU_INCLUDE_PTEX=${NUPARU_BUILD_PTEX}"
        "-DNUPARU_INCLUDE_PARTIO=${NUPARU_BUILD_PARTIO}"
        "-DNUPARU_INCLUDE_GLEW=${NUPARU_BUILD_GLEW}"
        "-DNUPARU_INCLUDE_CPUINFO=${NUPARU_BUILD_CPUINFO}"
        "-DNUPARU_INCLUDE_ZMQ=${NUPARU_BUILD_ZMQ}"
        "-DNUPARU_INCLUDE_HEADERS=${NUPARU_BUILD_HEADERS}"
        "-DNUPARU_INCLUDE_SOURCES=${NUPARU_BUILD_SOURCES}"
        "-DNUPARU_INCLUDE_BLOSC=${NUPARU_BUILD_BLOSC}"
        "-DNUPARU_INCLUDE_OPENVDB=${NUPARU_BUILD_OPENVDB}"
        "-DNUPARU_INCLUDE_OPENSUBDIV=${NUPARU_BUILD_OPENSUBDIV}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/assemble-package.cmake"
    DEPENDS nuparu-jsoncpp nuparu-glfw nuparu-zlib nuparu-Imath nuparu-openexr ${nuparu_tbb_dependency} ${nuparu_embree_dependency} ${nuparu_boost_dependency} ${nuparu_ptex_dependency} ${nuparu_partio_dependency} ${nuparu_osd_dependency} ${nuparu_blosc_dependency} ${nuparu_openvdb_dependency} ${nuparu_glew_dependency} ${nuparu_cpuinfo_dependency} ${nuparu_zmq_dependency} ${nuparu_headers_dependency} ${nuparu_sources_dependency}
    VERBATIM
)

enable_testing()
if(NUPARU_BUILD_ZMQ)
    add_test(NAME zmq-msvc-runtime-selection
        COMMAND ${CMAKE_COMMAND}
            "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-zmq-msvc-runtime"
            "-DFIXTURE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/zmq-msvc-runtime"
            "-DTEST_GENERATOR=${CMAKE_GENERATOR}"
            "-DHOOK=${CMAKE_CURRENT_SOURCE_DIR}/cmake/ZeroMQMSVCRuntime.cmake"
            "-DVERIFY=${CMAKE_CURRENT_SOURCE_DIR}/cmake/verify-zmq-msvc-runtime.cmake"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/zmq-msvc-runtime.cmake")
endif()
if(NUPARU_BUILD_GLEW AND NUPARU_BUILD_CPUINFO AND NUPARU_BUILD_ZMQ)
    add_test(NAME static-libraries-consumer
        COMMAND ${CMAKE_COMMAND}
            "-DPACKAGE_DIR=${CMAKE_INSTALL_PREFIX}"
            "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-static-libraries-consumer"
            "-DTEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/static-libraries-consumer"
            "-DTEST_GENERATOR=${CMAKE_GENERATOR}" "-DTEST_NAME=static-libraries"
            "-DTEST_EXECUTABLE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/graphics-dependency-consumer.cmake")
endif()
foreach(dependency ptex opensubdiv partio blosc openvdb headers sources)
    string(TOUPPER "${dependency}" dependency_upper)
    if(NUPARU_BUILD_${dependency_upper})
        add_test(NAME ${dependency}-consumer
            COMMAND ${CMAKE_COMMAND}
                "-DPACKAGE_DIR=${CMAKE_INSTALL_PREFIX}"
                "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-${dependency}-consumer"
                "-DTEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/${dependency}-consumer"
                "-DTEST_GENERATOR=${CMAKE_GENERATOR}" "-DTEST_NAME=${dependency}"
                "-DZLIB_NAME=${nuparu_zlib_package_name}"
                "-DEXPECT_CUDA=${nuparu_osd_CUDA}"
                "-DTEST_EXECUTABLE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/graphics-dependency-consumer.cmake")
    endif()
endforeach()
if(NUPARU_BUILD_BOOST)
    add_test(NAME boost-consumer
        COMMAND ${CMAKE_COMMAND}
            "-DPACKAGE_DIR=${CMAKE_INSTALL_PREFIX}"
            "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-boost-consumer"
            "-DTEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/boost-consumer"
            "-DTEST_GENERATOR=${CMAKE_GENERATOR}"
            "-DTEST_EXECUTABLE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/boost-consumer.cmake")
    if(NUPARU_BOOST_LEGACY_OPENVDB_ROOT)
        if(NOT NUPARU_BUILD_TBB)
            message(FATAL_ERROR "Legacy OpenVDB / Boost test requires NUPARU_BUILD_TBB=ON")
        endif()
        add_test(NAME legacy-openvdb-boost
            COMMAND ${CMAKE_COMMAND}
                "-DPACKAGE_DIR=${CMAKE_INSTALL_PREFIX}"
                "-DLEGACY_ROOT=${NUPARU_BOOST_LEGACY_OPENVDB_ROOT}"
                "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-legacy-openvdb-boost"
                "-DTEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy-openvdb-boost"
                "-DTEST_GENERATOR=${CMAKE_GENERATOR}"
                "-DTEST_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
                "-DTEST_OSX_ARCHITECTURES=${CMAKE_OSX_ARCHITECTURES}"
                "-DTEST_EXECUTABLE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy-openvdb-boost.cmake")
    endif()
endif()
if(NUPARU_BUILD_TBB)
    add_test(NAME tbb-consumer
        COMMAND ${CMAKE_COMMAND}
            "-DPACKAGE_DIR=${CMAKE_INSTALL_PREFIX}"
            "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-tbb-consumer"
            "-DTEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/tbb-consumer"
            "-DTEST_GENERATOR=${CMAKE_GENERATOR}"
            "-DTEST_EXECUTABLE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/tbb-consumer.cmake")
endif()
add_test(NAME ispc-release-selection
    COMMAND ${CMAKE_COMMAND} "-DISPC_SCRIPT=${CMAKE_CURRENT_SOURCE_DIR}/cmake/ISPC.cmake"
        "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-ispc"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/ispc.cmake")
add_test(NAME embree-isa-selection
    COMMAND ${CMAKE_COMMAND} "-DISA_SCRIPT=${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbreeISA.cmake"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/embree-isa.cmake")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/deps/embree/common/simd/arm/sse2neon.h")
    add_test(NAME embree-win-arm64-patch
        COMMAND ${CMAKE_COMMAND}
            "-DPATCH_SCRIPT=${CMAKE_CURRENT_SOURCE_DIR}/cmake/PatchEmbreeWinArm64.cmake"
            "-DEMBREE_HEADER=${CMAKE_CURRENT_SOURCE_DIR}/deps/embree/common/simd/arm/sse2neon.h"
            "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-embree-win-arm64-patch"
            "-DTEST_GENERATOR=${CMAKE_GENERATOR}"
            "-DTEST_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
            "-DTEST_EXECUTABLE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/embree-win-arm64-patch.cmake")
endif()
add_test(NAME tbb-windows-adapter
    COMMAND ${CMAKE_COMMAND}
        "-DTBB_CONFIG=${CMAKE_CURRENT_SOURCE_DIR}/cmake/NuparuTBB/TBBConfig.cmake"
        "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-tbb-windows"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/tbb-windows.cmake")
add_test(NAME package-assembly
    COMMAND ${CMAKE_COMMAND}
        "-DASSEMBLER=${CMAKE_CURRENT_SOURCE_DIR}/cmake/assemble-package.cmake"
        "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-package-assembly"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/package-assembly.cmake")
add_test(NAME package-consumer
    COMMAND ${CMAKE_COMMAND}
        "-DPACKAGE_DIR=${CMAKE_INSTALL_PREFIX}"
        "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-package-consumer"
        "-DTEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/package-consumer"
        "-DTEST_GENERATOR=${CMAKE_GENERATOR}"
        "-DTEST_EXECUTABLE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/package-consumer.cmake")
if(NUPARU_BUILD_EMBREE)
    add_test(NAME embree-consumer
        COMMAND ${CMAKE_COMMAND}
            "-DPACKAGE_DIR=${CMAKE_INSTALL_PREFIX}"
            "-DTEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-embree-consumer"
            "-DTEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/embree-consumer"
            "-DTEST_GENERATOR=${CMAKE_GENERATOR}"
            "-DTEST_EXECUTABLE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
            "-DNUPARU_TBB_ROOT=${NUPARU_TBB_ROOT}"
            "-DNUPARU_BUILD_TBB=${NUPARU_BUILD_TBB}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/embree-consumer.cmake")
endif()
