cmake_minimum_required(VERSION 3.20)
project(coramux 
    VERSION 1.0.0 
    DESCRIPTION "A lightweight command-line UI library for C++ similar to Ink"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Detect platform
if(WIN32)
    set(CORAMUX_PLATFORM "windows")
elseif(APPLE)
    set(CORAMUX_PLATFORM "macos")
else()
    set(CORAMUX_PLATFORM "linux")
endif()

# Options
option(CORAMUX_BUILD_TESTS "Build unit tests" ON)
option(CORAMUX_BUILD_EXAMPLES "Build example applications" ON)
option(CORAMUX_BUILD_SINGLE_HEADER "Build single-header version" ON)

# Main library
add_library(coramux)

target_sources(coramux PRIVATE
    src/coramux/canvas.cpp
    src/coramux/color.cpp
    src/coramux/config.cpp
    src/coramux/event.cpp
    src/coramux/layout.cpp
    src/coramux/mouse.cpp
    src/coramux/rect.cpp
    src/coramux/surface.cpp
    src/coramux/widgets.cpp
)

target_include_directories(coramux PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Enable exceptions
target_compile_options(coramux PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/EHsc>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-fexceptions>
)

# Add tests
if(CORAMUX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Add examples
if(CORAMUX_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Install targets
install(TARGETS coramux
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/coramux DESTINATION include)
