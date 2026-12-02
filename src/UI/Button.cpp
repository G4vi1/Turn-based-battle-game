#include "UI/Button.hpp"

/*
    Button represents a rectangular interface control.

    It stores its visual state, draws itself through Renderer, and uses the
    library-independent InputState to detect hover and click interactions.
*/

// Constructor.
//
// Stores the position, dimensions,
// and text of the button.

Button::Button(float x,
               float y,
               float width,
               float height,
               const std::string& text)
    : x(x),
      y(y),
      width(width),
      height(height),
      text(text)
{
}

// Draws the button.
//
// The button changes its appearance
// depending on its current state.

void Button::draw(Renderer& renderer)
{
    // Draw the button background.

    if (!enabled)
    {
        renderer.setDrawColor(
            75,
            75,
            75,
            255
        );
    }
    else if (pressed)
    {
        // Button is being pressed.

        renderer.setDrawColor(
            100,
            100,
            100,
            255
        );
    }
    else if (hovered)
    {
        // Mouse is over the button.

        renderer.setDrawColor(
            180,
            180,
            180,
            255
        );
    }
    else
    {
        // Normal button state.

        renderer.setDrawColor(
            140,
            140,
            140,
            255
        );
    }

    renderer.drawFilledRect(
        x,
        y,
        width,
        height
    );

    // Draw the button border.

    if (enabled)
    {
        renderer.setDrawColor(230, 230, 230, 255);
    }
    else
    {
        renderer.setDrawColor(120, 120, 120, 255);
    }

    renderer.drawRect(
        x,
        y,
        width,
        height
    );

    // Draw the button text.

    renderer.drawText(
        text.c_str(),
        x + 16,
        y + 17,
        20
    );
}

// Checks whether the button was clicked.

bool Button::isClicked(const InputState& input) const
{
    // Only react once, on the frame in which the button was pressed.

    if (!enabled || !input.primaryPressed)
    {
        return false;
    }

    // Mouse position.

    const float mouseX = input.mouseX;
    const float mouseY = input.mouseY;

    // Check if the click happened inside
    // the button rectangle.

    return mouseX >= x &&
           mouseX <= x + width &&
           mouseY >= y &&
           mouseY <= y + height;
}

// Checks whether the mouse is over the button.

bool Button::isHovered(float mouseX, float mouseY) const
{
    return enabled &&
           mouseX >= x &&
           mouseX <= x + width &&
           mouseY >= y &&
           mouseY <= y + height;
}

// Changes the hover state.

void Button::setHovered(bool hovered)
{
    this->hovered = hovered;
}

// Changes the pressed state.

void Button::setPressed(bool pressed)
{
    this->pressed = pressed;
}

void Button::setEnabled(bool enabled)
{
    // Disabled buttons cannot remain hovered or pressed.
    this->enabled = enabled;

    if (!enabled)
    {
        hovered = false;
        pressed = false;
    }
}

bool Button::isEnabled() const
{
    return enabled;
}

void Button::setText(const std::string& text)
{
    // Store the label that will be drawn on the next frame.
    this->text = text;
}
