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
  NAME           SDL3
  GIT_TAG        release-3.4.0
  GIT_REPOSITORY "https://github.com/libsdl-org/SDL"
)
CPMFindPackage(
  NAME           imgui
  GIT_TAG        v1.93.1-docking
  GIT_REPOSITORY "https://github.com/ocornut/imgui"
  DOWNLOAD_ONLY YES
)

set(EXE_NAME "engine.o")
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB IMGUI_SOURCES "${imgui_SOURCE_DIR}/*.cpp")
# file(GLOB IMGUI_BACKENDS "${imgui_SOURCE_DIR}/backends/*.cpp")
add_executable(
    ${EXE_NAME}
    ${SOURCES}
    ${IMGUI_SOURCES}
    # ${IMGUI_BACKENDS}
    # Main Backend
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlgpu3.cpp
    # Could use sdlrenderer3 if no gpu usage
)

target_include_directories(${EXE_NAME} PRIVATE
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
)


target_link_libraries(${EXE_NAME} PRIVATE 
  SDL3::SDL3
)