#ifndef UI_COLOR_HPP
#define UI_COLOR_HPP

#include <cstdint>

// Library-independent RGBA color used by the game interface.
struct UiColor
{
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
    std::uint8_t a = 255;
};

#endif
