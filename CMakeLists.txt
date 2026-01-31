cmake_minimum_required(VERSION 3.25)
project(shaderm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SHADERM_INSTALL_DIR ".")
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

add_subdirectory(Source/Core)
add_subdirectory(Source/CLI)