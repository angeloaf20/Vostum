cmake_minimum_required(VERSION 3.50)

project(tiny_gltf)

add_library(tiny_gltf 
    "src/tiny_gltf.h"
    "src/tiny_gltf.cc"
    "src/json.hpp"
    "src/tinygltf_json.h"
    "src/stb_image.h"
    "src/stb_image_write.h")

target_include_directories(tiny_gltf PUBLIC "src")