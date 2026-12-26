cmake_minimum_required(VERSION 4.4.0)
include(FetchContent)

set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
set(CMAKE_CXX_MODULE_STD 1)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES TRUE)
set(FETCHCONTENT_TRY_FIND_PACKAGE_MODE ALWAYS)

project(LatticeCxxPlugin
    VERSION 0.1
    DESCRIPTION "A C/C++ Plugin for Lattice"
    HOMEPAGE_URL "https://github.com/proatgram/LatticeCxxPlugin"
    LANGUAGES CXX
)

find_package(yaml-cpp REQUIRED)

FetchContent_Declare(
  Lattice
  GIT_REPOSITORY https://github.com/proatgram/Lattice.git
  GIT_TAG        main
)

FetchContent_MakeAvailable(Lattice)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_subdirectory(src)
