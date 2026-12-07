cmake_minimum_required(VERSION 3.22)
project(AGP_Project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 3.4 CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

# Warnings often point at real bugs, so the project is kept warning-free.
function(enable_warnings target)
    if (MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

option(ENGINE_ENABLE_ASAN "Build with AddressSanitizer" OFF)

if (ENGINE_ENABLE_ASAN)
    if (MSVC)
        # /RTC (on by default in Debug) is incompatible with /fsanitize=address.
        string(REGEX REPLACE "/RTC[^ ]*" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
        add_compile_options(/fsanitize=address /Zi)
        add_link_options(/INCREMENTAL:NO)
    else()
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address)
    endif()
endif()

add_subdirectory(AGP_Engine)   # the engine: a static library
add_subdirectory(AGP_Xenon)         # game 1: links the engine

# In Visual Studio, F5 runs the Shooter (not the library).
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Shooter)
