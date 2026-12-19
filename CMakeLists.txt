cmake_minimum_required(VERSION 3.24)

#ENGINE : NAME, VERSION, LANGUAGE
project(BreadEngine VERSION 0.1.0 LANGUAGES CXX)

#USE C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#PACKAGES
find_package(SDL3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

#PATH
find_path(STB_INCLUDE_DIRS "stb_image.h")
find_path(CGLTF_INCLUDE_DIRS "cgltf.h")

#ENGINE SOURCES DIRECTORY
add_subdirectory(BreadEngine)

#f5 RUN ENGINE
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT BreadEngine)