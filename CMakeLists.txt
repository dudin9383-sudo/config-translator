cmake_minimum_required(VERSION 3.16)
project(config_translator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(antlr4-runtime REQUIRED)

file(GLOB GEN_SRCS ${CMAKE_SOURCE_DIR}/generated/*.cpp)

add_executable(translator
    src/main.cpp
    src/Translator.cpp
    src/Value.cpp
    ${GEN_SRCS}
)

target_include_directories(translator PRIVATE
    src
    generated
    ${ANTLR4_INCLUDE_DIRS}
)

target_link_libraries(translator PRIVATE antlr4-runtime)