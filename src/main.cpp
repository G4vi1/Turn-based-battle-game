#include "UI/Renderer.hpp"
#include "UI/BattleScreen.hpp"
#include "UI/InputState.hpp"
#include "GameData/Characters.hpp"
#include "Battle.hpp"
#include "Audio/AudioEventQueue.hpp"
#include "Audio/AudioManager.hpp"

#include <raylib.h>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

#include <iostream>
#include <memory>

/*
    Application entry point for both desktop and WebAssembly builds.

    Desktop applications control their own execution with a while loop.
    Browsers cannot stay inside a permanent loop because they must continue
    processing page events. Emscripten therefore asks the browser to call
    runWebFrame once per animation frame.

    GameApplication owns the objects that must remain alive throughout the
    game. Both platforms call the same runFrame method, so input, updates, and
    drawing behave consistently without duplicating game logic.
*/

namespace
{
InputState readInput()
{
    const Vector2 mousePosition = GetMousePosition();
    const Vector2 mouseDelta = GetMouseDelta();

    InputState input;
    input.mouseX = mousePosition.x;
    input.mouseY = mousePosition.y;
    input.primaryPressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    input.primaryReleased = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
    input.primaryDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    input.mouseMoved = mouseDelta.x != 0.0f || mouseDelta.y != 0.0f;

    input.confirmPressed = IsKeyPressed(KEY_Z);
    input.cancelPressed = IsKeyPressed(KEY_X);
    input.menuUpPressed = IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP);
    input.menuDownPressed = IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN);
    input.menuLeftPressed = IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT);
    input.menuRightPressed = IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT);

    input.moveUp = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
    input.moveDown = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
    input.moveLeft = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
    input.moveRight = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
    input.aimModifier = IsKeyDown(KEY_SPACE);
    input.shoot = IsKeyDown(KEY_Z);
    return input;
}

class GameApplication
{
public:
    GameApplication()
        : hero(createHero()),
          enemy(createEnemy()),
          battle(hero, enemy, &audioEvents),
          battleScreen(renderer, battle, &audioEvents)
    {
    }

    bool initialize()
    {
        if (!renderer.initialize()) return false;
        audioManager.initialize();
        return true;
    }

    bool runFrame()
    {
        if (WindowShouldClose() || battleScreen.shouldClose())
        {
            return false;
        }

        const InputState input = readInput();
        battleScreen.handleInput(input);
        battleScreen.update(GetFrameTime(), input);
        for (AudioEvent event : audioEvents.consume())
        {
            audioManager.play(event);
        }
        battleScreen.draw();
        return true;
    }

    ~GameApplication()
    {
        audioManager.shutdown();
        renderer.shutdown();
    }

private:
    Renderer renderer;
    AudioEventQueue audioEvents;
    AudioManager audioManager;
    Character hero;
    Character enemy;
    Battle battle;
    BattleScreen battleScreen;
};

#ifdef __EMSCRIPTEN__
std::unique_ptr<GameApplication> webApplication;

void runWebFrame()
{
    if (!webApplication->runFrame())
    {
        emscripten_cancel_main_loop();
        webApplication.reset();
        EM_ASM({ Module.closeGame(); });
    }
}
#endif
}

int main()
{
#ifdef __EMSCRIPTEN__
    webApplication = std::make_unique<GameApplication>();

    if (!webApplication->initialize())
    {
        std::cerr << "Failed to initialize raylib.\n";
        return 1;
    }

    // The browser calls this function once per animation frame.
    emscripten_set_main_loop(runWebFrame, 0, true);
#else
    GameApplication application;

    if (!application.initialize())
    {
        std::cerr << "Failed to initialize raylib.\n";
        return 1;
    }

    while (application.runFrame())
    {
    }
#endif

    return 0;
}
