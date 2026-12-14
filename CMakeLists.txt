cmake_minimum_required(VERSION 3.16)
project(2DGameEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SFML_DIR "${CMAKE_SOURCE_DIR}/external/SFML-2.6.2/lib/cmake/SFML")

find_package(SFML 2.6 COMPONENTS system window graphics audio REQUIRED)

file(GLOB_RECURSE SOURCES
    src/*.cpp
)

set(RESOURCE_FILES resources.rc)

add_executable(2DGameEngine ${SOURCES} ${RESOURCE_FILES})
set_target_properties(2DGameEngine PROPERTIES OUTPUT_NAME "2DGameEngineDemo")

target_include_directories(2DGameEngine PRIVATE include)

target_link_libraries(2DGameEngine
    sfml-system
    sfml-window
    sfml-graphics
    sfml-audio
)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -mwindows")

add_custom_command(TARGET 2DGameEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/external/SFML-2.6.2/bin"
    $<TARGET_FILE_DIR:2DGameEngine>
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/dlls"
    $<TARGET_FILE_DIR:2DGameEngine>
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets"
    $<TARGET_FILE_DIR:2DGameEngine>/assets)