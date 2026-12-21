cmake_minimum_required(VERSION 3.28)
project(outlaw CXX)

set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_GRAPHICS OFF)
set(SFML_BUILD_NETWORK OFF)

include(FetchContent)
FetchContent_Declare(sfml URL https://github.com/SFML/SFML/archive/refs/tags/3.0.2.tar.gz)
FetchContent_MakeAvailable(sfml)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(outlaw ${SOURCES})
target_include_directories(outlaw PRIVATE vendor)

target_compile_features(outlaw PRIVATE cxx_std_20)
target_compile_options(outlaw PRIVATE
    "$<$<CXX_COMPILER_ID:MSVC>:/W4>"
    "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra>"
)
target_link_libraries(outlaw PRIVATE SFML::Window)
