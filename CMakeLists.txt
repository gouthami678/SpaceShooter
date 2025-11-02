cmake_minimum_required(VERSION 3.10)
project(SpaceShooter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

find_package(SFML 2.6 COMPONENTS system window graphics audio REQUIRED)

file(GLOB SOURCES src/*.cpp)
add_executable(SpaceShooter ${SOURCES})

target_include_directories(SpaceShooter PRIVATE include)
target_link_libraries(SpaceShooter sfml-system sfml-window sfml-graphics sfml-audio)

# ✅ Copy assets to build folder
add_custom_command(
    TARGET SpaceShooter POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/assets
)

# ✅ Copy all required SFML DLLs
file(GLOB SFML_DLLS
    "${SFML_DIR}/../../../bin/*.dll"
)

foreach(DLL ${SFML_DLLS})
    add_custom_command(
        TARGET SpaceShooter POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${DLL}
            ${CMAKE_BINARY_DIR}
    )
endforeach()
