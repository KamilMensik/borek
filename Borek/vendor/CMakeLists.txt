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

add_subdirectory(imgui)
target_link_libraries(BOREK imgui)

add_subdirectory(stb)
target_link_libraries(BOREK stb)

add_subdirectory(yaml-cpp)
target_link_libraries(BOREK yaml-cpp)

add_subdirectory(imguismo)
target_link_libraries(BOREK imguismo)

add_subdirectory(spdlog)
target_link_libraries(BOREK spdlog)

add_subdirectory(msdf-atlas-gen)
target_link_libraries(BOREK msdf-atlas-gen)

add_subdirectory(freetype)
target_link_libraries(BOREK freetype)

add_subdirectory(miniaudio)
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
