#ifndef CORAMUX_EVENT_HPP
#define CORAMUX_EVENT_HPP

#include <cstdint>

#include <coramux/mouse.hpp>

namespace coramux
{

    enum class KeyCode : std::uint16_t
    {
        Unknown = 0,
        Backspace,
        Tab,
        Enter,
        Escape,
        Space,
        Up,
        Down,
        Left,
        Right,
        Home,
        End,
        PageUp,
        PageDown,
        Insert,
        Delete,
        F1,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
    };

    enum KeyModifier : std::uint8_t
    {
        None = 0,
        Ctrl = 1u << 0,
        Alt = 1u << 1,
        Shift = 1u << 2,
        Super = 1u << 3,
    };

    struct KeyEvent
    {
        KeyCode code = KeyCode::Unknown;
        char32_t rune = U'\0';
        std::uint8_t modifiers = None;
        bool pressed = true;
    };

    struct ResizeEvent
    {
        int columns = 0;
        int rows = 0;
    };

    enum class EventType : std::uint8_t
    {
        None = 0,
        Key,
        Mouse,
        Resize,
        Quit,
    };

    struct Event
    {
        EventType type = EventType::None;
        KeyEvent key{};
        MouseEvent mouseEvent{};
        ResizeEvent resizeEvent{};

        static Event keyDown(KeyCode code, char32_t rune = U'\0', std::uint8_t modifiers = None) noexcept;
        static Event keyUp(KeyCode code, char32_t rune = U'\0', std::uint8_t modifiers = None) noexcept;
        static Event fromMouse(const MouseEvent &event) noexcept;
        static Event fromResize(int columns, int rows) noexcept;
        static Event quit() noexcept;
    };

    [[nodiscard]] constexpr bool hasModifier(std::uint8_t modifiers, KeyModifier modifier) noexcept
    {
        return (modifiers & static_cast<std::uint8_t>(modifier)) != 0;
    }

} // namespace coramux

#endif // CORAMUX_EVENT_HPP
