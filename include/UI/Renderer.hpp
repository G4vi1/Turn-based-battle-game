#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "UiColor.hpp"
#include <cstdint>

/*
    Renderer draws the game's visual elements on the screen. It hides the
    graphics library from the other interface classes.
*/
class Renderer
{
public:

    // Initializes raylib and creates the game window.

    bool initialize();

    // Closes the window and releases graphical resources.

    void shutdown();

    // Clears the current frame.

    void clear();

    // Displays the current frame.

    void present();

    // Sets the drawing color.

    void setDrawColor(
        std::uint8_t r,
        std::uint8_t g,
        std::uint8_t b,
        std::uint8_t a
    );

    // Draws a filled rectangle.

    void drawFilledRect(
        float x,
        float y,
        float width,
        float height
    );

    // Draws the border of a rectangle.

    void drawRect(
        float x,
        float y,
        float width,
        float height
    );

    void drawFilledTriangle(float x1, float y1, float x2, float y2,
                            float x3, float y3);

    // Draws text on the screen.

    void drawText(
        const char* text, // Null-terminated text string.
        float x,
        float y,
        float size
    );

private:
    // Drawing operations use the last color selected by setDrawColor.
    UiColor currentColor{255, 255, 255, 255};
};

#endif
