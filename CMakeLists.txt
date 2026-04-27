cmake_minimum_required(VERSION 3.16)
project(italiano CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(SDL2 REQUIRED)

# Dear ImGui sources (submodule)
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl2.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

add_executable(italiano
    src/main.cpp
    ${IMGUI_SOURCES}
)

target_include_directories(italiano PRIVATE
    src
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(italiano PRIVATE
    OpenGL::GL
    ${SDL2_LIBRARIES}
)

if(MSVC)
    target_compile_options(italiano PRIVATE /W4)
else()
    target_compile_options(italiano PRIVATE -Wall -Wextra -Wpedantic)
endif()
