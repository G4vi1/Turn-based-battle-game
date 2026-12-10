cmake_minimum_required(VERSION 3.22)

project(TurnBasedBattleGame LANGUAGES C CXX)

# Generate the compilation database used by editors and language servers.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# Keep raylib fixed to a stable release so every environment uses the same API.
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# raylib selects its WebGL backend when CMake is running through Emscripten.
if(EMSCRIPTEN)
    set(PLATFORM Web CACHE STRING "raylib target platform" FORCE)
endif()

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz
    URL_HASH SHA256=df7a13129b1bec9e73a6962efff170beba310ee6eab8f94cd000b7316b4db5ee
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(game
    src/main.cpp
    src/Battle.cpp
    src/Character.cpp
    src/Skill.cpp
    src/Item.cpp
    src/Inventory.cpp
    src/Game.cpp

    src/Audio/AudioEventQueue.cpp
    src/Audio/AudioManager.cpp

    # Bullet Hell runtime architecture and individual attack patterns.
    src/BulletHell/Arena.cpp
    src/BulletHell/AttackDirector.cpp
    src/BulletHell/AttackPattern.cpp
    src/BulletHell/Bullet.cpp
    src/BulletHell/BulletEmitter.cpp
    src/BulletHell/PatternRegistry.cpp
    src/BulletHell/Soul.cpp
    src/BulletHell/SoulProjectile.cpp
    src/BulletHell/Target.cpp

    src/BulletHell/Patterns/ShadowRain.cpp
    src/BulletHell/Patterns/DarkDownpour.cpp
    src/BulletHell/Patterns/AbyssalBarrage.cpp
    src/BulletHell/Patterns/TwinEclipse.cpp
    src/BulletHell/Patterns/AbyssSpiral.cpp
    src/BulletHell/Patterns/VoidGate.cpp
    src/BulletHell/Patterns/FallingScythes.cpp
    src/BulletHell/Patterns/AbyssHunter.cpp
    src/BulletHell/Patterns/FallingLances.cpp
    src/BulletHell/Patterns/DreadMaze.cpp

    src/GameData/Characters.cpp

    src/Actions/AttackAction.cpp
    src/Actions/DefendAction.cpp
    src/Actions/ItemAction.cpp

    src/UI/Renderer.cpp
    src/UI/BattleScreen.cpp
    src/UI/Button.cpp
    src/UI/HealthBar.cpp
)

target_include_directories(game PRIVATE include)
target_compile_features(game PRIVATE cxx_std_17)
target_link_libraries(game PRIVATE raylib)

if(EMSCRIPTEN)
    # An HTML suffix asks Emscripten to create a launch page beside the
    # JavaScript and WebAssembly files.
    set_target_properties(game PROPERTIES
        SUFFIX ".html"
        LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html"
    )

    target_link_options(game PRIVATE
        "SHELL:--shell-file ${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html"
        "-sUSE_GLFW=3"
        "-sWASM=1"
        "-sASYNCIFY"
        "-sALLOW_MEMORY_GROWTH=1"
        "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/resources@/resources"
    )
endif()
