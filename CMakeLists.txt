cmake_minimum_required(VERSION 3.28.3)

project(graphics_course)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

#-- AI fix as I work in Linux and TA or exam censors might be on windows --
# GLFW: use the system package if there is one (e.g. libglfw3-dev on Linux),
# otherwise download and build it (Windows has no system GLFW).
find_package(glfw3 3.3 QUIET)
if(NOT glfw3_FOUND)
    include(FetchContent)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(glfw)
endif()
#-- AI end --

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
    deps/imgui-docking
    src
    src/ui
    src/common
    src/assets
    src/glfw
    src/api/opengl
)

target_link_libraries(engine_deps INTERFACE
    glfw
    OpenGL::GL
)



# executable
add_executable(graphics_course
    ${ENGINE_SOURCES}
    ${THIRD_PARTY_C_SOURCES}
    ${IMGUI_SOURCES}
)


target_link_libraries(graphics_course PRIVATE engine_deps)
target_compile_definitions(graphics_course PRIVATE)


#-- AI fix as I work in Linux and TA or exam censors might be on windows --
# Put the exe in build/bin/ (the $<1:...> stops Visual Studio adding a Debug/ subfolder)
set(OUTPUT_DIR ${CMAKE_BINARY_DIR}/bin)
set_target_properties(graphics_course PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY $<1:${OUTPUT_DIR}>
)

# Sync res/ next to the exe whenever any resource file changes.
# The stamp file records when res/ was last copied; the copy only reruns
# when a file in res/ is newer than the stamp.
file(GLOB_RECURSE RESOURCE_FILES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/res/*)
set(RESOURCE_STAMP ${CMAKE_BINARY_DIR}/res.stamp)
add_custom_command(
    OUTPUT ${RESOURCE_STAMP}
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/res
            ${OUTPUT_DIR}/res
    COMMAND ${CMAKE_COMMAND} -E touch ${RESOURCE_STAMP}
    DEPENDS ${RESOURCE_FILES}
)
add_custom_target(sync_resources ALL DEPENDS ${RESOURCE_STAMP})
#-- AI end--


add_dependencies(graphics_course sync_resources)
