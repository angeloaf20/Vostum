cmake_minimum_required(VERSION 3.50)

project(Vostum)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory("thirdparty/SDL3")
add_subdirectory("thirdparty/glm")
add_subdirectory("thirdparty/tiny_gltf")
add_subdirectory("thirdparty/tinyobjloader")

add_executable(Vostum 
    "code/main.cpp" 
    "code/system.h" 
    "code/render.h" 
    "code/render_main.cpp" 
    "code/sys_main.cpp"
    "code/input.h" 
    "code/config.h" 
    "code/config_init.cpp"
    "code/event.h"
    "code/input.cpp"
    "code/event.cpp")

target_include_directories(Vostum PUBLIC "code")

target_link_libraries(Vostum PRIVATE d3d11 dxgi d3dcompiler SDL3::SDL3 glm tiny_gltf tinyobjloader)