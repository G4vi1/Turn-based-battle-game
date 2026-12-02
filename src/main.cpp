#include "UI/Renderer.hpp"
#include "UI/BattleScreen.hpp"
#include "UI/InputState.hpp"
#include "GameData/Characters.hpp"
#include "Battle.hpp"

#include <SDL3/SDL.h>
#include <iostream>

using namespace std;

int main()
{
    // Creates the renderer responsible for
    // communicating with SDL.

    Renderer renderer;

    // Initializes SDL, the window and the renderer.

    if (!renderer.initialize())
    {
        cout << "Failed to initialize SDL.\n";
        return 1;
    }

    // Creates the battle screen responsible for

    Character hero = createHero();
    Character enemy = createEnemy();
    Battle battle(hero, enemy);

    // Creates the battle screen responsible for

    BattleScreen battleScreen(
        renderer,
        battle
    );

    // Main application loop control.

    bool running = true;

    SDL_Event event;
    Uint64 previousFrameTime = SDL_GetTicks();

    // Main loop.

    while (running)
    {
        InputState input;

        const Uint64 currentFrameTime = SDL_GetTicks();
        const float deltaTime =
            static_cast<float>(currentFrameTime - previousFrameTime) / 1000.0f;
        previousFrameTime = currentFrameTime;

        // Processes every SDL event generated
        // since the previous frame.

        while (SDL_PollEvent(&event)){
        
            if (event.type == SDL_EVENT_QUIT){
                running = false;
            }

            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
                event.button.button == SDL_BUTTON_LEFT)
            {
                input.primaryPressed = true;
            }

            if (event.type == SDL_EVENT_MOUSE_BUTTON_UP &&
                event.button.button == SDL_BUTTON_LEFT)
            {
                input.primaryReleased = true;
            }
        }

        const auto mouseButtons = SDL_GetMouseState(&input.mouseX, &input.mouseY);
        input.primaryDown = (mouseButtons & SDL_BUTTON_LMASK) != 0;

        const bool* keyboardState = SDL_GetKeyboardState(nullptr);
        input.moveUp = keyboardState[SDL_SCANCODE_W] || keyboardState[SDL_SCANCODE_UP];
        input.moveDown = keyboardState[SDL_SCANCODE_S] || keyboardState[SDL_SCANCODE_DOWN];
        input.moveLeft = keyboardState[SDL_SCANCODE_A] || keyboardState[SDL_SCANCODE_LEFT];
        input.moveRight = keyboardState[SDL_SCANCODE_D] || keyboardState[SDL_SCANCODE_RIGHT];

        battleScreen.handleInput(input);

        if (battleScreen.shouldClose())
        {
            running = false;
        }

        if (!running)
        {
            break;
        }

        battleScreen.update(deltaTime, input);

        // Draws the entire battle screen.

        battleScreen.draw();
    }

    // Releases SDL resources.

    renderer.shutdown();

    return 0;
}
