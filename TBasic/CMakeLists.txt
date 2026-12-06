cmake_minimum_required(VERSION 3.28)

project(Ir77TBasic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# built on its own, TBasic pulls in its sibling Ir77RT; inside a parent project Ir77RT is already a target
if(NOT TARGET Ir77RT)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../Ir77RT ${CMAKE_CURRENT_BINARY_DIR}/Ir77RT)
endif()

# TBasic is header-only
add_library(Ir77TBasic INTERFACE)

target_include_directories(Ir77TBasic
    INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/dictionary
    ${CMAKE_CURRENT_SOURCE_DIR}/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/operand
    ${CMAKE_CURRENT_SOURCE_DIR}/server
)

target_compile_features(Ir77TBasic INTERFACE cxx_std_20)

target_link_libraries(Ir77TBasic INTERFACE
    "$<LINK_LIBRARY:WHOLE_ARCHIVE,Ir77RT>"
)

add_executable(TBasicExample example/main.cpp)

target_link_libraries(TBasicExample PRIVATE Ir77TBasic)
