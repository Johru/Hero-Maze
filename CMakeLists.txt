cmake_minimum_required(VERSION 3.20)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "C:/Users/johru/programming/c++/vcpkg/scripts/buildsystems/vcpkg.cmake")
endif()
project(heromaze)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(heromaze ${SOURCES})

target_link_libraries(heromaze PRIVATE
    SDL2::SDL2
    SDL2::SDL2main
    SDL2_image::SDL2_image
    SDL2_ttf::SDL2_ttf
)

target_compile_definitions(heromaze PRIVATE
    CMAKE_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)