cmake_minimum_required(VERSION 3.10)

project(AsteroidBlaster LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(AsteroidBlaster main.cpp
                               bullet.h bullet.cpp
                               spaceship.h spaceship.cpp)

target_link_libraries(AsteroidBlaster sfml-graphics sfml-window sfml-system)

install(TARGETS AsteroidBlaster
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# === Copy assets to build directory ===
add_custom_command(TARGET AsteroidBlaster POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets" "${CMAKE_BINARY_DIR}/assets"
)
