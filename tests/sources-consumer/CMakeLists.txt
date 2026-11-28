cmake_minimum_required(VERSION 3.20)
project(NuparuSourcesConsumer LANGUAGES C CXX)
find_package(NuparuSources CONFIG REQUIRED)
add_executable(sources-consumer main.cpp
    "${NUPARU_PACKAGE_SOURCES_DIR}/imgui/imgui.cpp"
    "${NUPARU_PACKAGE_SOURCES_DIR}/imgui/imgui_draw.cpp"
    "${NUPARU_PACKAGE_SOURCES_DIR}/imgui/imgui_tables.cpp"
    "${NUPARU_PACKAGE_SOURCES_DIR}/imgui/imgui_widgets.cpp"
    "${NUPARU_PACKAGE_SOURCES_DIR}/imnodes/imnodes.cpp"
    "${NUPARU_PACKAGE_SOURCES_DIR}/rmsd/rmsd.c"
    "${NUPARU_PACKAGE_SOURCES_DIR}/sobol/sobol.cpp")
target_compile_features(sources-consumer PRIVATE cxx_std_17)
target_link_libraries(sources-consumer PRIVATE Nuparu::sources)
