cmake_minimum_required(VERSION 3.20)
project(PixelForge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)

add_executable(PixelForge
    src/main.cpp
    src/app.cpp
    src/canvas.cpp
    src/tools.cpp
    src/history.cpp
    src/fileio.cpp
    src/editor.cpp
    src/ui.cpp
    src/dialogs.cpp
)

target_compile_options(PixelForge PRIVATE -Wall -Wextra)
target_link_libraries(PixelForge PRIVATE raylib)

file(COPY "${CMAKE_SOURCE_DIR}/assets" DESTINATION "${CMAKE_BINARY_DIR}")
add_custom_command(TARGET PixelForge POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:PixelForge>/assets"
)

# Release builds open without a console window.
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set_target_properties(PixelForge PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
