find_package(tomlplusplus CONFIG REQUIRED)

add_library(shaderm_core)
add_library(shaderm::core ALIAS shaderm_core)

file(GLOB_RECURSE SHADERM_CORE_PUBLIC_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/Public/*.hpp")
file(GLOB_RECURSE SHADERM_CORE_PRIVATE_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Private/*.cpp")

target_sources(shaderm_core
    PRIVATE
        ${SHADERM_CORE_PRIVATE_FILES}
    PUBLIC
        ${SHADERM_CORE_PUBLIC_FILES}
)

target_include_directories(shaderm_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Public
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Private
)

if(WIN32)
    target_compile_definitions(shaderm_core PRIVATE SHADERM_PLATFORM_WINDOWS)
elseif(APPLE)
    target_compile_definitions(shaderm_core PRIVATE SHADERM_PLATFORM_MACOS)
elseif(UNIX AND NOT APPLE)
    target_compile_definitions(shaderm_core PRIVATE SHADERM_PLATFORM_LINUX)
endif()

# Use toml++ header only
get_target_property(TOML_INCLUDE_DIR tomlplusplus::tomlplusplus INTERFACE_INCLUDE_DIRECTORIES)
target_include_directories(shaderm_core PRIVATE ${TOML_INCLUDE_DIR})


install(TARGETS shaderm_core
    LIBRARY DESTINATION ${SHADERM_INSTALL_DIR}
)

set_target_properties(shaderm_core PROPERTIES
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH "$ORIGIN"
)
