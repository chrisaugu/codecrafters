cmake_minimum_required(VERSION 3.13)

project(shell-starter-cpp)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp src/*.hpp)

set(CMAKE_CXX_STANDARD 23) # Enable the C++23 standard

add_executable(shell ${SOURCE_FILES})

target_link_libraries(shell PRIVATE readline)
# set(CMAKE_TOOLCHAIN_FILE "~/vcpkg/scripts/buildsystems/vcpkg.cmake")
# "-DCMAKE_TOOLCHAIN_FILE=/home/chrisaugu/projects/personal/codecrafters-shell-cpp/vcpkg/scripts/buildsystems/vcpkg.cmake

# export VCPKG_ROOT=/home/chrisaugu/projects/personal/codecrafters-shell-cpp/vcpkg
# export PATH=$VCPKG_ROOT:$PATH