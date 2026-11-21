cmake_minimum_required(VERSION 3.28.3)

project(graphics_course)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

add_library(engine_deps INTERFACE)

set(THIRD_PARTY_C_SOURCES
    deps/glad/glad.c
)
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    src/*.cpp
    src/*.h
)

set(IMGUI_SOURCES
    deps/imgui-docking/imgui.cpp
    deps/imgui-docking/imgui_demo.cpp
    deps/imgui-docking/imgui_draw.cpp
    deps/imgui-docking/imgui_tables.cpp
    deps/imgui-docking/imgui_widgets.cpp
    deps/imgui-docking/imgui_impl_glfw.cpp
    deps/imgui-docking/imgui_impl_opengl3.cpp
)

set(IMGUI_HEADERS
    deps/imgui-docking/*.h
)

target_include_directories(engine_deps INTERFACE
    deps/glad
    deps/glm
    deps/khr
    src
    src/q1
    src/glfw
    src/api/opengl
)

target_link_libraries(engine_deps INTERFACE
    glfw
    OpenGL::GL
)



# Editor executable
add_executable(graphics_course
    ${ENGINE_SOURCES}
    ${THIRD_PARTY_C_SOURCES}
    ${IMGUI_SOURCES}
)


target_link_libraries(graphics_course PRIVATE engine_deps)
target_compile_definitions(graphics_course PRIVATE)


# Sync res/ to build folder whenever any resource file changes
add_custom_target(sync_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/res
            ${CMAKE_BINARY_DIR}/res
    DEPENDS ${RESOURCE_FILES}
)
add_dependencies(graphics_course sync_resources)
