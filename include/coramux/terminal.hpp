#ifndef CORAMUX_TERMINAL_HPP
#define CORAMUX_TERMINAL_HPP

#include <coramux/config.hpp>
#include <coramux/exceptions.hpp>

#include <cstdint>
#include <iostream>
#include <istream>
#include <ostream>
#include <string_view>

namespace coramux
{
    class Renderer;

    /**
     * @enum Key
     * @brief Symbolic keys produced by terminal input decoding.
     */
    enum class Key
    {
        Unknown,
        Character,
        Enter,
        Escape,
        Backspace,
        Tab,
        Up,
        Down,
        Left,
        Right,
        Home,
        End,
        PageUp,
        PageDown,
        Delete,
        Insert,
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
        Quit
    };

    /**
     * @enum MouseButton
     * @brief Mouse buttons reported by terminal input.
     */
    enum class MouseButton
    {
        None,
        Left,
        Middle,
        Right,
        WheelUp,
        WheelDown,
        WheelLeft,
        WheelRight,
        Extra1,
        Extra2
    };

    /**
     * @enum MouseAction
     * @brief Mouse interaction type.
     */
    enum class MouseAction
    {
        Move,
        Press,
        Release,
        Drag,
        Scroll
    };

    /**
     * @enum EventKind
     * @brief Decoded terminal input event category.
     */
    enum class EventKind
    {
        None,
        Key,
        Mouse,
        Resize
    };

    /**
     * @struct InputEvent
     * @brief Represents one decoded input event.
     */
    struct InputEvent
    {
        EventKind kind = EventKind::None;
        Key key = Key::Unknown;
        char32_t character = U'\0';
        bool ctrl = false;
        bool alt = false;
        bool shift = false;
        MouseButton button = MouseButton::None;
        MouseAction action = MouseAction::Move;
        Position position{};
        Size size{};
    };

    namespace detail
    {
        Size terminal_size();
        bool enable_virtual_terminal();
    } // namespace detail

    /**
     * @class Terminal
     * @brief High-level terminal helper for ANSI control and input handling.
     */
    class Terminal
    {
    public:
        explicit Terminal(std::ostream &output = std::cout);

        [[nodiscard]] Size size() const;
        [[nodiscard]] bool supports_ansi() const noexcept;

        void clear();
        void enter_alternate_screen();
        void leave_alternate_screen();
        void save_cursor();
        void restore_cursor();
        void move_cursor(Position position);
        void move_cursor(std::uint32_t x, std::uint32_t y);
        void hide_cursor();
        void show_cursor();
        void set_mouse_tracking(bool enabled);
        void write(std::string_view text);
        void present(const Renderer &renderer);
        InputEvent read_event(std::istream &input);

    private:
        std::ostream *output_ = nullptr;
        bool ansi_enabled_ = false;
        bool alt_screen_ = false;
        bool cursor_hidden_ = false;
    };

} // namespace coramux

#endif // CORAMUX_TERMINAL_HPP
