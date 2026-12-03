cmake_minimum_required(VERSION 3.25)
project(AGP_Engine)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Libraries
#find_package(box2d CONFIG REQUIRED)
include(FetchContent)

FetchContent_Declare(
        box2d
        GIT_TAG v3.2.0
        GIT_REPOSITORY https://github.com/erincatto/box2d.git
)

FetchContent_MakeAvailable(box2d)

FetchContent_Declare(
        SDL3
        GIT_TAG release-3.4.18
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_SHALLOW TRUE
)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)   # no SDL3.dll / libSDL3.dylib to ship
set(SDL_STATIC ON  CACHE BOOL "" FORCE)   # link SDL3 into our executable
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL3)

FetchContent_Declare(
        glm
        GIT_TAG 1.0.3
        GIT_REPOSITORY https://github.com/g-truc/glm.git
)

FetchContent_MakeAvailable(glm)

set(GLAD_DIR ${PROJECT_SOURCE_DIR}/external_deps/glad)

set(DEPS_DIRS
        ${PROJECT_SOURCE_DIR}/external_deps
        ${GLAD_DIR})

set(DEPS_SOURCES
        ${GLAD_DIR}/glad.c
        include/AGP_Engine/Core/ECS/Components/Animator.h
        src/Core/ECS/Components/Animator.cpp
        src/Core/ECS/Components/SpriteRenderer.cpp
        include/AGP_Engine/Graphics/Camera2D.h
        src/Core/ECS/Components/Transform2D.cpp
        src/Graphics/Camera2D.cpp
        include/AGP_Engine/Input/InputManager.h
        src/Input/InputManager.cpp)

set(PROJECT_SOURCES
        src/Core/Engine.cpp
        src/Core/Window.cpp
        src/Graphics/Renderer.cpp
        src/Core/Level.cpp
        src/Resources/ResourceManager.cpp
        src/Resources/Shader.cpp
        include/AGP_Engine/Resources/Shader.h
        src/Core/ECS/Entity.cpp
        include/AGP_Engine/Core/ECS/Entity.h
        include/AGP_Engine/Core/ECS/Components/Transform2D.h
        include/AGP_Engine/Core/ECS/Components/SpriteRenderer.h
        include/AGP_Engine/Graphics/Primitives/QuadMesh.h
        include/AGP_Engine/Graphics/GLObjects.h
        src/Graphics/GLObjects.cpp
        src/Graphics/QuadMesh.cpp
        src/Graphics/QuadMesh.cpp
        include/AGP_Engine/Graphics/Camera2D.h
        src/Graphics/Camera2D.cpp
        include/AGP_Engine/Core/ECS/Components/Animator.h
        src/Core/ECS/Components/Animator.cpp
        src/Core/ECS/Components/SpriteRenderer.cpp
        include/AGP_Engine/Utility/Delegate.h
        src/main.cpp
        include/AGP_Engine/Graphics/Camera2D.h
        src/Core/ECS/Components/Transform2D.cpp
        src/Graphics/Camera2D.cpp
        include/AGP_Engine/Resources/Texture2D.h
        src/Resources/Texture2D.cpp
        external_deps/stb/stb_image.cpp
        include/AGP_Engine/Resources/TextureManager.cpp
        include/AGP_Engine/Resources/TextureManager.h
        external_deps/stb/stb_rect_pack.cpp
        src/Physics/PhysicsWorld2D.cpp
        include/AGP_Engine/Physics/PhysicsWorld2D.h
        include/AGP_Engine/Physics/CollisionLayer.h
        src/Physics/CollisionShape2D.cpp
        include/AGP_Engine/Physics/CollisionShape2D.h
        src/Physics/BoxCollisionShape2D.cpp
        include/AGP_Engine/Physics/BoxCollisionShape2D.h
        include/AGP_Engine/Input/InputManager.h
        src/Core/ECS/Components/RigidBody2D.cpp
        include/AGP_Engine/Core/ECS/Components/RigidBody2D.h
        src/Input/InputManager.cpp
        include/AGP_Engine/Utility/DelegateVariable.h
        include/AGP_Engine/Resources/ResourceLoadDescriptor.h
)


if (MSVC)
    add_compile_options(/Zc:preprocessor)
endif()

add_library(AGP_Engine STATIC
        ${DEPS_SOURCES}
        ${PROJECT_SOURCES}
        include/AGP_Engine/Core/ECS/Components/Animator.h
        src/Core/ECS/Components/Animator.cpp
        src/Core/ECS/Components/SpriteRenderer.cpp
        include/AGP_Engine/Graphics/Camera2D.h
        src/Core/ECS/Components/Transform2D.cpp
        src/Graphics/Camera2D.cpp
        include/AGP_Engine/Input/InputManager.h
        src/Input/InputManager.cpp)




target_compile_definitions(AGP_Engine PUBLIC
        $<$<CONFIG:Debug>:DEBUG>
        SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders/"
        TEXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/textures/"
)

target_include_directories(AGP_Engine PUBLIC
        include
        ${DEPS_DIRS}
)

target_include_directories(AGP_Engine PRIVATE include/AGP_Engine)

target_link_libraries(AGP_Engine PUBLIC
        box2d::box2d
        SDL3::SDL3-static
        glm::glm
)
