cmake_minimum_required(VERSION 3.25)

add_executable(AGP_Xenon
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
        include/Combat.h
        src/Effects.cpp
        include/Effects.h
        src/BitmapText.cpp
        include/BitmapText.h
        include/XenonCommon.h
        src/Projectile.cpp
        src/Pickup.cpp
        src/Combat.cpp
        src/Effects.cpp
        src/BitmapText.cpp
        include/ShooterGame.h
        src/ShooterGame.cpp
)

# Tests, uncomment to enable
#include(tests.cmake)

target_include_directories(AGP_Xenon PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(
        AGP_Xenon PRIVATE AGP_Engine)

engine_add_runtime_files(AGP_Xenon)
add_custom_command(TARGET AGP_Xenon POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:AGP_Xenon>/assets
)

# When started from Visual Studio or Xcode, run the game from its own folder.
set_target_properties(AGP_Xenon PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY  "$<TARGET_FILE_DIR:AGP_Xenon>"
        XCODE_SCHEME_WORKING_DIRECTORY "$<TARGET_FILE_DIR:AGP_Xenon>"
)

# Copy the ASAN DLL to the game folder.
if (MSVC AND ENGINE_ENABLE_ASAN)
    get_filename_component(MSVC_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    add_custom_command(TARGET AGP_Xenon POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MSVC_BIN_DIR}/clang_rt.asan_dynamic-x86_64.dll"
            $<TARGET_FILE_DIR:AGP_Xenon>
    )
endif()

