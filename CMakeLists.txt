cmake_minimum_required(VERSION 3.14)
project(bmf_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
  pybind11
  GIT_REPOSITORY https://github.com/pybind/pybind11.git
  GIT_TAG        master  # you can pin a release tag like v2.11.1
)
FetchContent_MakeAvailable(pybind11)

# Create the python extension module (name must match PYBIND11_MODULE)
pybind11_add_module(bmf_example
    src/bindings.cpp
    src/lib.cpp
)

# (Optional) if lib.h is in src, pybind11_add_module will find it;
# otherwise you can add include directories:
target_include_directories(bmf_example PRIVATE ${CMAKE_SOURCE_DIR}/src)
