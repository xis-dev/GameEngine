cmake_minimum_required(VERSION 3.25)
project(AGP_Xenon)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(../AGP_Engine AGP_Engine)

add_executable(AGP_Xenon src/main.cpp
        src/ShooterLevel.cpp
        src/ScrollingBackground.cpp
        src/ScrollingRockLayer.cpp
        src/EnemySpawner.cpp
        include/ShooterLevel.h
        include/ScrollingBackground.h
        include/ScrollingRockLayer.h
        include/EnemySpawner.h
        include/ShooterCharacter.cpp
        include/ShooterCharacter.h
        include/Enemy.cpp
        include/Enemy.h
        include/Health.cpp
        include/Health.h
        include/Loner.cpp
        include/Loner.h
        include/Rusher.cpp
        include/Rusher.h
        include/RusherSpawner.h
        include/BitmapText.h
        include/BitmapText.h
        include/Combat.h
        include/Effects.h
        include/Pickup.h
        include/Projectile.h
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
