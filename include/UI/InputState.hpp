#ifndef INPUT_STATE_HPP
#define INPUT_STATE_HPP

// Input data used by the game during one frame.
// The platform layer fills this structure using SDL, raylib, or another API.
struct InputState
{
    float mouseX = 0.0f;
    float mouseY = 0.0f;

    bool primaryPressed = false;
    bool primaryReleased = false;
    bool primaryDown = false;
    bool mouseMoved = false;

    bool confirmPressed = false;
    bool cancelPressed = false;
    bool menuUpPressed = false;
    bool menuDownPressed = false;
    bool menuLeftPressed = false;
    bool menuRightPressed = false;

    bool moveUp = false;
    bool moveDown = false;
    bool moveLeft = false;
    bool moveRight = false;
    bool aimModifier = false;
    bool shoot = false;
};

#endif
