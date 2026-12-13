cmake_minimum_required(VERSION 3.28)

project(Ir77Tensor LANGUAGES CXX)

# header-only: CIr77Integer.hpp, CIr77Float.hpp, CIr77Arithmetic.hpp, CIr77Buffer.hpp and CIr77Bitstream.hpp
add_library(Ir77Tensor INTERFACE)

target_include_directories(Ir77Tensor INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

target_compile_features(Ir77Tensor INTERFACE cxx_std_20)

# the tests, only when Tensor is built on its own
if(PROJECT_IS_TOP_LEVEL)
    add_executable(Ir77TensorTest test/main.cpp)
    target_link_libraries(Ir77TensorTest PRIVATE Ir77Tensor)
endif()
