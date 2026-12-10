#include "UI/Renderer.hpp"

#include <raylib.h>

/*
    Renderer lifecycle with raylib:

    1. InitWindow creates the native window and graphics context.
    2. clear starts a frame and paints its background.
    3. Drawing functions submit rectangles and text to the current frame.
    4. present finishes the frame and displays it.
    5. CloseWindow releases the window and graphics resources.
*/

bool Renderer::initialize()
{
    InitWindow(1280, 720, "Turn Based Battle Game");
    SetTargetFPS(60);
    return IsWindowReady();
}

void Renderer::shutdown()
{
    if (IsWindowReady())
    {
        CloseWindow();
    }
}

void Renderer::clear()
{
    // Every raylib drawing frame must begin with BeginDrawing.
    BeginDrawing();
    ClearBackground(BLACK);
}

void Renderer::present()
{
    // EndDrawing sends the completed frame to the window.
    EndDrawing();
}

void Renderer::setDrawColor(
    std::uint8_t r,
    std::uint8_t g,
    std::uint8_t b,
    std::uint8_t a
)
{
    currentColor = {r, g, b, a};
}

void Renderer::drawFilledRect(
    float x,
    float y,
    float width,
    float height
)
{
    const Rectangle rectangle{x, y, width, height};
    const Color color{
        currentColor.r,
        currentColor.g,
        currentColor.b,
        currentColor.a
    };

    DrawRectangleRec(rectangle, color);
}

void Renderer::drawRect(
    float x,
    float y,
    float width,
    float height
)
{
    const Rectangle rectangle{x, y, width, height};
    const Color color{
        currentColor.r,
        currentColor.g,
        currentColor.b,
        currentColor.a
    };

    DrawRectangleLinesEx(rectangle, 1.0f, color);
}

void Renderer::drawFilledTriangle(float x1, float y1, float x2, float y2,
                                  float x3, float y3)
{
    const Color color{currentColor.r, currentColor.g, currentColor.b, currentColor.a};
    // raylib expects the vertices in counter-clockwise order. Reordering the
    // last two vertices makes the triangle a back face and it is culled.
    DrawTriangle(Vector2{x1, y1}, Vector2{x2, y2}, Vector2{x3, y3}, color);
}

void Renderer::drawText(
    const char* text,
    float x,
    float y,
    float size
)
{
    // raylib provides a default font, so no external font file is required.
    DrawTextEx(
        GetFontDefault(),
        text,
        Vector2{x, y},
        size,
        1.0f,
        RAYWHITE
    );
}
