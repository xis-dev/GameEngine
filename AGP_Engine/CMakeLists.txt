cmake_minimum_required(VERSION 3.25)

# Libraries
find_package(box2d CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

# Needed to use __VA_OPT__ on MSVC
if (MSVC)
    add_compile_options(/Zc:preprocessor)
endif()

set(ENGINE_SHADER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders CACHE INTERNAL "")

function(engine_add_runtime_files target)
    add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${ENGINE_SHADER_DIR}
            $<TARGET_FILE_DIR:${target}>/shaders
    )
endfunction()

set(GLAD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external_deps/glad)

set(DEPS_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/external_deps)

set(DEPS_SOURCES
        ${DEPS_DIRS}/stb/stb_image.cpp
        ${DEPS_DIRS}/stb/stb_rect_pack.cpp
        include/AGP_Engine/Core/ECS/Components/Animator.h
        src/Core/ECS/Components/Animator.cpp
        src/Core/ECS/Components/SpriteRenderer.cpp
        include/AGP_Engine/Graphics/Camera2D.h
        src/Core/ECS/Components/Transform2D.cpp
        src/Graphics/Camera2D.cpp
        include/AGP_Engine/Input/InputManager.h
        src/Input/InputManager.cpp
)

set(PROJECT_SOURCES
        src/Core/Engine.cpp
        src/Core/Window.cpp
        src/Graphics/GLContext.cpp
        src/Graphics/GLRenderer.cpp
        src/Core/Level.cpp
        src/Resources/ResourceManager.cpp
        src/Resources/GLShader.cpp
        include/AGP_Engine/Resources/GLShader.h
        src/Core/ECS/Entity.cpp
        include/AGP_Engine/Core/ECS/Entity.h
        include/AGP_Engine/Core/ECS/Components/Transform2D.h
        include/AGP_Engine/Core/ECS/Components/SpriteRenderer.h
        include/AGP_Engine/Graphics/Primitives/GLQuadMesh.h
        include/AGP_Engine/Graphics/GLObjects.h
        src/Graphics/GLObjects.cpp
        src/Graphics/GLQuadMesh.cpp
        src/Graphics/GLQuadMesh.cpp
        include/AGP_Engine/Graphics/Camera2D.h
        include/AGP_Engine/Graphics/GLContext.h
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
        src/Resources/TextureManager.cpp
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
        src/Graphics/GLRenderer.h
        include/AGP_Engine/Core/Game.cpp
        include/AGP_Engine/Core/Game.h
        include/AGP_Engine/Core/EngineConfig.h
)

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


target_compile_definitions(AGP_Engine PRIVATE
        $<$<CONFIG:Debug>:DEBUG>
        SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders/"
)

target_include_directories(AGP_Engine PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_include_directories(AGP_Engine PRIVATE
        ${DEPS_DIRS}
        ${CMAKE_CURRENT_SOURCE_DIR}/include/AGP_Engine
        ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(AGP_Engine PRIVATE
        box2d::box2d
        SDL3::SDL3
        glad::glad
        glm::glm
)

enable_testing(AGP_Engine)
