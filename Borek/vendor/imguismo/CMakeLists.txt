add_library(imguismo STATIC "./GraphEditor.cpp"
                            "./ImCurveEdit.cpp"
                            "./ImGradient.cpp"
                            "./ImGuizmo.cpp"
                            "./ImSequencer.cpp")

target_include_directories(imguismo PRIVATE "./../glfw/include"
                                            "./../imgui"
                                            "./")
