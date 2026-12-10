cmake_minimum_required(VERSION 3.28)

project(Ir77TBasic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# the module is a shared library and links Ir77RT into it, so Ir77RT has to be position independent
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# built on its own, TBasic pulls in its sibling Ir77RT; inside a parent project Ir77RT is already a target
if(NOT TARGET Ir77RT)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../Ir77RT ${CMAKE_CURRENT_BINARY_DIR}/Ir77RT)
endif()

# the module a host loads by name: libIr77TBasic.so; its entry point is Ir77CreateDispatch
add_library(Ir77TBasic SHARED server/Ir77TBasic.cpp)

set_target_properties(Ir77TBasic PROPERTIES
    OUTPUT_NAME Ir77TBasic
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

target_include_directories(Ir77TBasic
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/dictionary
    ${CMAKE_CURRENT_SOURCE_DIR}/interface
    ${CMAKE_CURRENT_SOURCE_DIR}/operand
    ${CMAKE_CURRENT_SOURCE_DIR}/server
)

target_compile_features(Ir77TBasic PUBLIC cxx_std_20)

target_link_libraries(Ir77TBasic PRIVATE
    "$<LINK_LIBRARY:WHOLE_ARCHIVE,Ir77RT>"
)
