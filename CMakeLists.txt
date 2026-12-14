cmake_minimum_required(VERSION 3.50)

project(Vostum)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

find_package(Vulkan REQUIRED COMPONENTS glslang glslangValidator SPIRV-Tools volk)

option(SDL_EXAMPLES OFF)
option(SDL_TEST_LIBRARY OFF)
option(SDL_EXAMPLES_LINK_SHARED OFF)

add_subdirectory("thirdparty/SDL3")
add_subdirectory("thirdparty/vk-bootstrap")
add_subdirectory("thirdparty/glm")
add_subdirectory("thirdparty/vma")
add_subdirectory("thirdparty/tiny_gltf")
add_subdirectory("thirdparty/tinyobjloader")

add_executable(Vostum 
    "code/main.cpp" 
	"code/window_service.hpp"
	"code/window_service.cpp"
	"code/render_service.hpp"
	"code/render_service.cpp"
	"code/window_handle.hpp"
	"code/core.hpp"
	"code/game.hpp"
	"code/game.cpp"
	"code/event.hpp"
	"code/event_dispatcher.hpp"
	"code/event_dispatcher.cpp"
	"code/event_listener.hpp"
	"code/input_service.cpp"
	"code/input_service.hpp"
	"code/deletion_queue.hpp"
	"code/deletion_queue.cpp"
)

target_include_directories(Vostum PUBLIC "code")

target_link_libraries(Vostum PRIVATE Vulkan::Vulkan Vulkan::volk GPUOpen::VulkanMemoryAllocator SDL3::SDL3 vk-bootstrap glm tiny_gltf tinyobjloader)
