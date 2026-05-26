#include <coramux/event.hpp>

#ifdef CORAMUX_IMPLEMENTATION

namespace coramux
{
    Event Event::keyDown(KeyCode code, char32_t rune, std::uint8_t modifiers) noexcept
    {
        Event event{};
        event.type = EventType::Key;
        event.key = KeyEvent{code, rune, modifiers, true};
        return event;
    }

    Event Event::keyUp(KeyCode code, char32_t rune, std::uint8_t modifiers) noexcept
    {
        Event event{};
        event.type = EventType::Key;
        event.key = KeyEvent{code, rune, modifiers, false};
        return event;
    }

    Event Event::fromMouse(const MouseEvent &mouseEvent) noexcept
    {
        Event event{};
        event.type = EventType::Mouse;
        event.mouseEvent = mouseEvent;
        return event;
    }

    Event Event::fromResize(int columns, int rows) noexcept
    {
        Event event{};
        event.type = EventType::Resize;
        event.resizeEvent = ResizeEvent{columns, rows};
        return event;
    }

    Event Event::quit() noexcept
    {
        Event event{};
        event.type = EventType::Quit;
        return event;
    }

} // namespace coramux

#endif // CORAMUX_IMPLEMENTATION
