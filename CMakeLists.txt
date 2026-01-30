cmake_minimum_required(VERSION 3.28)
project(puzzler LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(puzzler ${CMAKE_SOURCE_DIR}/src/main.cpp)

target_include_directories(puzzler PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_compile_features(puzzler PRIVATE cxx_std_20)
set_target_properties(puzzler PROPERTIES
    COMPILE_WARNING_AS_ERROR ON
)

if(MSVC)
    target_compile_options(puzzler PRIVATE /W4)
else()
    target_compile_options(puzzler PRIVATE -Wall -Wextra)
endif()
