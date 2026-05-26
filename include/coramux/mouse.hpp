#ifndef CORAMUX_MOUSE_HPP
#define CORAMUX_MOUSE_HPP

#include <cstdint>

namespace coramux
{

    enum class MouseButton : std::uint8_t
    {
        None = 0,
        Left,
        Middle,
        Right,
        WheelUp,
        WheelDown,
        Forward,
        Back,
    };

    enum class MouseAction : std::uint8_t
    {
        Move = 0,
        Press,
        Release,
        Drag,
        Scroll,
    };

    struct MouseEvent
    {
        int x = 0;
        int y = 0;
        int deltaX = 0;
        int deltaY = 0;
        MouseButton button = MouseButton::None;
        MouseAction action = MouseAction::Move;
        std::uint8_t modifiers = 0;
    };

} // namespace coramux

#endif // CORAMUX_MOUSE_HPP
