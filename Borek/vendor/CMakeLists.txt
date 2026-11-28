if (UNIX AND NOT APPLE)
        find_program(WAYLAND_SCANNER_EXECUTABLE NAMES wayland-scanner)

        find_package(PkgConfig QUIET)
        if (PkgConfig_FOUND)
                pkg_check_modules(BOREK_WAYLAND QUIET
                        "wayland-client>=0.2.7"
                        "wayland-cursor>=0.2.7"
                        "wayland-egl>=0.2.7"
                        "xkbcommon>=0.5.0")
        endif()

        if (WAYLAND_SCANNER_EXECUTABLE AND BOREK_WAYLAND_FOUND)
                set(GLFW_BUILD_WAYLAND ON CACHE BOOL "Build support for Wayland")
        else()
                if (GLFW_BUILD_WAYLAND)
                        message(STATUS
                                "Disabling GLFW Wayland support: wayland-scanner or Wayland development files not found")
                endif()
                set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "Build support for Wayland" FORCE)
        endif()
endif()

add_subdirectory(glfw)
target_link_libraries(BOREK glfw)

add_subdirectory(glad)
target_link_libraries(BOREK GLAD)

add_library(imgui STATIC
        imgui/imgui.cpp
        imgui/imgui_demo.cpp
        imgui/imgui_draw.cpp
        imgui/imgui_tables.cpp
        imgui/imgui_widgets.cpp
        imgui/misc/cpp/imgui_stdlib.cpp)
target_include_directories(imgui PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/glfw/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui/backends"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui")
target_link_libraries(BOREK imgui)

add_subdirectory(stb)
target_link_libraries(BOREK stb)

file(GLOB YAML_CPP_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/yaml-cpp/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/yaml-cpp/src/contrib/*.cpp")
add_library(yaml-cpp STATIC ${YAML_CPP_SOURCES})
target_include_directories(yaml-cpp
        PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/yaml-cpp/include"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/yaml-cpp/src")
target_compile_definitions(yaml-cpp PUBLIC YAML_CPP_STATIC_DEFINE)
target_link_libraries(BOREK yaml-cpp)

add_library(imguismo STATIC
        imguismo/GraphEditor.cpp
        imguismo/ImCurveEdit.cpp
        imguismo/ImGradient.cpp
        imguismo/ImGuizmo.cpp
        imguismo/ImSequencer.cpp)
target_include_directories(imguismo PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/glfw/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/imgui"
        "${CMAKE_CURRENT_SOURCE_DIR}/imguismo")
target_link_libraries(imguismo PUBLIC imgui)
target_link_libraries(BOREK imguismo)

add_library(spdlog STATIC
        spdlog/src/spdlog.cpp
        spdlog/src/stdout_sinks.cpp
        spdlog/src/color_sinks.cpp
        spdlog/src/file_sinks.cpp
        spdlog/src/async.cpp
        spdlog/src/cfg.cpp
        spdlog/src/bundled_fmtlib_format.cpp)
target_include_directories(spdlog PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/spdlog/include")
target_compile_definitions(spdlog PUBLIC SPDLOG_COMPILED_LIB)
target_link_libraries(BOREK spdlog)

add_subdirectory(freetype)
target_link_libraries(BOREK freetype)

include("${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/cmake/version.cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/msdfgen/cmake/version.cmake")

file(GLOB MSDF_ATLAS_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/msdf-atlas-gen/*.cpp")
list(REMOVE_ITEM MSDF_ATLAS_SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/msdf-atlas-gen/main.cpp")
file(GLOB MSDFGEN_CORE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/msdfgen/core/*.cpp")
file(GLOB MSDFGEN_EXT_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/msdfgen/ext/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/msdfgen/lib/*.cpp")

add_library(msdf-atlas-gen STATIC
        ${MSDF_ATLAS_SOURCES}
        ${MSDFGEN_CORE_SOURCES}
        ${MSDFGEN_EXT_SOURCES})
target_include_directories(msdf-atlas-gen PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen"
        "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/msdfgen"
        "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/artery-font-format")
target_compile_definitions(msdf-atlas-gen PUBLIC
        MSDF_ATLAS_VERSION=${MSDF_ATLAS_VERSION}
        MSDF_ATLAS_VERSION_MAJOR=${MSDF_ATLAS_VERSION_MAJOR}
        MSDF_ATLAS_VERSION_MINOR=${MSDF_ATLAS_VERSION_MINOR}
        MSDF_ATLAS_VERSION_REVISION=${MSDF_ATLAS_VERSION_REVISION}
        MSDF_ATLAS_COPYRIGHT_YEAR=${MSDF_ATLAS_COPYRIGHT_YEAR}
        MSDFGEN_VERSION=${MSDFGEN_VERSION}
        MSDFGEN_VERSION_MAJOR=${MSDFGEN_VERSION_MAJOR}
        MSDFGEN_VERSION_MINOR=${MSDFGEN_VERSION_MINOR}
        MSDFGEN_VERSION_REVISION=${MSDFGEN_VERSION_REVISION}
        MSDFGEN_COPYRIGHT_YEAR=${MSDFGEN_COPYRIGHT_YEAR}
        MSDF_ATLAS_PUBLIC=
        MSDFGEN_PUBLIC=
        MSDFGEN_EXT_PUBLIC=
        MSDFGEN_EXTENSIONS
        MSDFGEN_USE_CPP11
        MSDFGEN_DISABLE_SVG
        MSDFGEN_USE_LIBPNG)
find_package(PNG REQUIRED)
target_link_libraries(msdf-atlas-gen PUBLIC freetype PNG::PNG)
target_link_libraries(BOREK msdf-atlas-gen)

add_library(miniaudio STATIC miniaudio/miniaudio.c)
target_include_directories(miniaudio PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/miniaudio")
target_link_libraries(BOREK miniaudio)

add_subdirectory(hat-trie-master)
target_link_libraries(BOREK tsl_hat_trie)

add_subdirectory(im-neo-sequencer)
target_link_libraries(BOREK im-neo-sequencer)

# Add ImSearch - Cant bother to fork it.
add_library(imsearch STATIC "./imsearch/imsearch.cpp")
target_include_directories(imsearch PRIVATE "./imsearch"
                                            "./imgui")
target_link_libraries(BOREK imsearch)

target_include_directories(BOREK PUBLIC "./spdlog/include"
                                        "./../vendor"
                                        "./magic_enum/include"
                                        "./glfw/include"
                                        "./glad/include"
                                        "./imgui"
                                        "./glm"
                                        "./stb"
                                        "./yaml-cpp/include"
                                        "./msdf-atlas-gen"
                                        "./freetype/include",
                                        "./miniaudio",
                                        "./bfe/src",
                                        "./hat-trie-master/include")
