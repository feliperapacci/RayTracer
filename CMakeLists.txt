cmake_minimum_required(VERSION 3.25...4.5)

project(RayTracer)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(stb STATIC vendored/stb/stb_implementation.cpp)
target_include_directories(stb PUBLIC vendored/stb/)

file(GLOB_RECURSE FOLDER_SCENES CONFIGURE_DEPENDS "scenes/*.cpp")

add_executable(RayTracer 
    src/main.cpp
    ${FOLDER_SCENES})

target_include_directories(RayTracer PRIVATE include)

target_link_libraries(RayTracer PUBLIC
    stb)

target_compile_definitions(RayTracer PRIVATE ASSET_DIR="${CMAKE_SOURCE_DIR}/assets")
