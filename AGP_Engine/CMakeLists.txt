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

set(ENGINE_SOURCES
        src/Core/Engine.cpp
        src/Core/Window.cpp
        src/Core/ECS/Components/Animator.cpp
        src/Core/ECS/Components/RigidBody2D.cpp
        src/Core/ECS/Components/SpriteRenderer.cpp
        src/Core/ECS/Components/Transform2D.cpp
        src/Core/ECS/Entity.cpp
        src/Core/Level.cpp
        src/Graphics/Camera2D.cpp
        src/Graphics/OpenGL/GLContext.cpp
        src/Graphics/OpenGL/GLObjects.cpp
        src/Graphics/OpenGL/GLQuadMesh.cpp
        src/Graphics/OpenGL/GLRenderer.cpp
        src/Input/InputManager.cpp
        src/Physics/BoxCollisionShape2D.cpp
        src/Physics/CollisionShape2D.cpp
        src/Physics/PhysicsWorld2D.cpp
        src/Resources/GLShader.cpp
        src/Resources/ResourceManager.cpp
        src/Resources/Texture2D.cpp
        src/Resources/TextureManager.cpp
        src/Resources/TextureTypes.cpp
        src/Resources/GPUTexture2D.cpp
        src/Resources/SpriteSheet.cpp
        src/main.cpp
        external_deps/stb/stb_image.cpp
        external_deps/stb/stb_rect_pack.cpp
)

set(ENGINE_PUBLIC_HEADERS
        include/AGP_Engine/Core/ECS/Components/Animator.h
        include/AGP_Engine/Core/ECS/Components/Component.h
        include/AGP_Engine/Core/ECS/Components/RigidBody2D.h
        include/AGP_Engine/Core/ECS/Components/SpriteRenderer.h
        include/AGP_Engine/Core/ECS/Components/Transform2D.h
        include/AGP_Engine/Core/ECS/Entity.h
        include/AGP_Engine/Core/Engine.h
        include/AGP_Engine/Core/EngineConfig.h
        include/AGP_Engine/Core/Game.h
        include/AGP_Engine/Core/Level.h
        include/AGP_Engine/Core/Window.h
        include/AGP_Engine/Graphics/Camera2D.h
        include/AGP_Engine/Graphics/Renderer.h
        include/AGP_Engine/Input/InputManager.h
        include/AGP_Engine/Physics/CollisionLayer.h
        include/AGP_Engine/Physics/CollisionShape2D.h
        include/AGP_Engine/Physics/PhysicsWorld2D.h
        include/AGP_Engine/Resources/Resource.h
        include/AGP_Engine/Resources/ResourceLoadDescriptor.h
        include/AGP_Engine/Resources/ResourceManager.h
        include/AGP_Engine/Resources/Texture2D.h
        include/AGP_Engine/Resources/TextureManager.h
        include/AGP_Engine/Resources/TextureTypes.h
        src/Resources/GPUTexture2D.h
        include/AGP_Engine/Resources/SpriteSheet.h
        include/AGP_Engine/Utility/Delegate.h
        include/AGP_Engine/Utility/DelegateVariable.h
        include/AGP_Engine/Utility/Utility.h
)

set(ENGINE_PRIVATE_HEADERS
        src/Graphics/OpenGL/GLContext.h
        src/Graphics/OpenGL/GLObjects.h
        src/Graphics/OpenGL/GLQuadMesh.h
        src/Graphics/OpenGL/GLRenderer.h
        src/Resources/GLShader.h
        src/Graphics/Vertex.h
)

add_library(AGP_Engine STATIC
        ${ENGINE_SOURCES}
        ${ENGINE_PUBLIC_HEADERS}
        ${ENGINE_PRIVATE_HEADERS}
)


target_compile_definitions(AGP_Engine PRIVATE
        $<$<CONFIG:Debug>:DEBUG>
        SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders/"
)

target_include_directories(AGP_Engine PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_include_directories(AGP_Engine PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/external_deps
        ${CMAKE_CURRENT_SOURCE_DIR}/include/AGP_Engine
        ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(AGP_Engine PRIVATE
        box2d::box2d
        SDL3::SDL3
        glad::glad
        PUBLIC
        glm::glm
)

enable_testing(AGP_Engine)
