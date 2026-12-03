#ifndef BUTTON_HPP
#define BUTTON_HPP

#include "Renderer.hpp"
#include "InputState.hpp"
#include <string>

class Button
{
public:

    // Constructor

    Button(float x,
           float y,
           float width,
           float height,
           const std::string& text);

    // Draws the button.

    void draw(Renderer& renderer);

    bool isClicked(const InputState& input) const;

    bool isHovered(float mouseX, float mouseY) const;

    void setHovered(bool hovered);

    void setPressed(bool pressed);

    // Enables or disables interaction with the button.

    void setEnabled(bool enabled);

    bool isEnabled() const;

    // Sets the button text.

    void setText(const std::string& text);

private:

    // Button position.

    float x;
    float y;

    // Button size.

    float width;
    float height;

    // Button text.

    std::string text;

    // Checks if the mouse is over the button.

    bool hovered = false;

    // Checks if the button is pressed.

    bool pressed = false;

    // Disabled buttons remain visible but cannot be selected.

    bool enabled = true;

};

#endif
