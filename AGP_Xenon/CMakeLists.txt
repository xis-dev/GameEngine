cmake_minimum_required(VERSION 3.25)
project(AGP_Xenon)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(../AGP_Engine AGP_Engine)

add_executable(AGP_Xenon src/main.cpp
        include/ShooterLevel.h
        src/ShooterLevel.cpp
        include/ShooterCharacter.h
        include/ShooterCharacter.cpp
        include/Enemy.cpp
        include/Enemy.h
        src/Health.cpp
        include/Health.h
        src/Projectile.cpp
        include/Projectile.h
        src/Pickup.cpp
        include/Pickup.h
        src/Combat.cpp
        include/Combat.h
        src/Effects.cpp
        include/Effects.h
        src/BitmapText.cpp
        include/BitmapText.h
        include/XenonCommon.h
)

#include(tests.cmake)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}
)
target_link_libraries(
        ${PROJECT_NAME} PUBLIC

        AGP_Engine
)
