cmake_minimum_required(VERSION 4.0)
project(PhysicsEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(
  DOWNLOAD
  https://github.com/cpm-cmake/CPM.cmake/releases/download/v0.40.8/CPM.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake
  EXPECTED_HASH SHA256=78ba32abdf798bc616bab7c73aac32a17bbd7b06ad9e26a6add69de8f3ae4791
)

include(${CMAKE_CURRENT_BINARY_DIR}/cmake/CPM.cmake)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/CMake")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/CMake")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/CMake")



CPMFindPackage(
  NAME           SFML3
  GIT_TAG        3.1.0
  GIT_REPOSITORY "https://github.com/SFML/SFML"
)
CPMFindPackage(
  NAME           imgui
  GIT_TAG        v1.91.9-docking
  GIT_REPOSITORY "https://github.com/ocornut/imgui"
  DOWNLOAD_ONLY YES
)
CPMFindPackage(
  NAME           imgui-sfml
  GIT_TAG        v3.0
  GIT_REPOSITORY "https://github.com/SFML/imgui-sfml"
  OPTIONS
    "IMGUI_DIR ${imgui_SOURCE_DIR}"
    "IMGUI_SFML_FIND_SFML OFF"
)

set(EXE_NAME "engine.o")
file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(
    ${EXE_NAME}
    ${SOURCES}
)

target_link_libraries(${EXE_NAME} PRIVATE 
  SFML::Graphics
  ImGui-SFML::ImGui-SFML
)