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

# the module a host loads by name: libIr77TBasic.so; its entry point is Ir77CreateDispatch
add_library(Ir77TBasicModule SHARED server/Ir77TBasic.cpp)

set_target_properties(Ir77TBasicModule PROPERTIES
    OUTPUT_NAME Ir77TBasic
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

target_link_libraries(Ir77TBasicModule PRIVATE Ir77TBasic)

# the example is a host: it never links the module, it loads it at run time from beside itself.
# ENABLE_EXPORTS puts the host's Ir77RT symbols in its dynamic table, so the module binds to them: one Ir77RetLog,
# one set of GUID constants, instead of a private copy of each inside the module
add_executable(TBasicExample example/main.cpp)

set_target_properties(TBasicExample PROPERTIES
    ENABLE_EXPORTS ON
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH "$ORIGIN"
)

target_include_directories(TBasicExample PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/dictionary)

target_link_libraries(TBasicExample PRIVATE Ir77RT ${CMAKE_DL_LIBS})

add_dependencies(TBasicExample Ir77TBasicModule)
