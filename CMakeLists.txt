cmake_minimum_required(VERSION 3.15)
project(pydep_repro LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# find pybind11 (via package or fallback to FetchContent)
find_package(pybind11 QUIET)
if(NOT pybind11_FOUND)
  include(FetchContent)
  FetchContent_Declare(pybind11
    GIT_REPOSITORY https://github.com/pybind/pybind11.git
    GIT_TAG        v2.11.1
  )
  FetchContent_MakeAvailable(pybind11)
endif()

# 1) Build a shared C++ library (libcommon)
add_library(common SHARED src/common.cpp src/common.h)
target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
# on Windows we want the DLL name to be libcommon.dll (export symbols)
set_target_properties(common PROPERTIES OUTPUT_NAME "common")

# 2) Build the _hmp Python extension that links to libcommon
pybind11_add_module(_hmp src/hmp_bindings.cpp)
target_link_libraries(_hmp PRIVATE common)
target_include_directories(_hmp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 3) Build the _bmf Python extension that links against _hmp and libcommon
#    Link to the target _hmp so the produced import lib is used (and dependency recorded).
if (APPLE)
    pybind11_add_module(_bmf src/bmf_bindings.cpp)
    target_link_libraries(_bmf PRIVATE common)
    set_target_properties(_bmf PROPERTIES LINK_FLAGS "-undefined dynamic_lookup")
else()
    pybind11_add_module(_bmf src/bmf_bindings.cpp)
    target_link_libraries(_bmf PRIVATE _hmp common)
endif()

target_include_directories(_bmf PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# installation targets (optional)
install(TARGETS _hmp _bmf common
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib)
