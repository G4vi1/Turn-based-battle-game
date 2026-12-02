#include "UI/Renderer.hpp"
#include "UI/BattleScreen.hpp"
#include "UI/InputState.hpp"
#include "GameData/Characters.hpp"
#include "Battle.hpp"

#include <raylib.h>
#include <iostream>

using namespace std;

int main()
{
    Renderer renderer;

    if (!renderer.initialize())
    {
        cout << "Failed to initialize raylib.\n";
        return 1;
    }

    Character hero = createHero();
    Character enemy = createEnemy();
    Battle battle(hero, enemy);
    BattleScreen battleScreen(renderer, battle);

    // raylib updates its input state once per frame.
    while (!WindowShouldClose() && !battleScreen.shouldClose())
    {
        const Vector2 mousePosition = GetMousePosition();

        InputState input;
        input.mouseX = mousePosition.x;
        input.mouseY = mousePosition.y;
        input.primaryPressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        input.primaryReleased = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
        input.primaryDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        const Vector2 mouseDelta = GetMouseDelta();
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

        battleScreen.handleInput(input);
        battleScreen.update(GetFrameTime(), input);
        battleScreen.draw();
    }

    renderer.shutdown();
    return 0;
}
