add_executable(shaderm)

file(GLOB_RECURSE SHADERM_SOURCE_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp")

target_sources(shaderm
    PRIVATE
        ${SHADERM_SOURCE_FILES})

target_include_directories(shaderm
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Source)

target_link_libraries(shaderm
    PRIVATE
        shaderm::core)

if(WIN32)
    target_compile_definitions(shaderm PRIVATE SHADERM_PLATFORM_WINDOWS)
elseif(APPLE)
    target_compile_definitions(shaderm PRIVATE SHADERM_PLATFORM_MACOS)
elseif(UNIX AND NOT APPLE)
    target_compile_definitions(shaderm PRIVATE SHADERM_PLATFORM_LINUX)
endif()


install(TARGETS shaderm
    RUNTIME DESTINATION ${SHADERM_INSTALL_DIR}
)

set_target_properties(shaderm PROPERTIES
    BUILD_RPATH "$ORIGIN"
    INSTALL_RPATH "$ORIGIN"
)