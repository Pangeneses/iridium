cmake_minimum_required(VERSION 4.2.3)

project(Ir77RT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE Ir77RT_SOURCES
    "*.cpp"
)

add_library(Ir77RT STATIC ${Ir77RT_SOURCES})

target_include_directories(Ir77RT
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/dictionary
    ${CMAKE_CURRENT_SOURCE_DIR}/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/runtime
    ${CMAKE_CURRENT_SOURCE_DIR}/server
    ${CMAKE_CURRENT_SOURCE_DIR}/types
    ${CMAKE_CURRENT_SOURCE_DIR}/variable
)

target_compile_features(Ir77RT PRIVATE cxx_std_20)

include(FetchContent)