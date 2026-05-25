#include <coramux/renderer.hpp>
#include <coramux/terminal.hpp>

#include <iostream>

namespace coramux
{
    Terminal::Terminal(std::ostream &output)
        : output_(&output), ansi_enabled_(detail::enable_virtual_terminal())
    {
    }

    Size Terminal::size() const
    {
        const Size measured = detail::terminal_size();
        if (measured.width == 0 || measured.height == 0)
        {
            return {80, 24};
        }
        return measured;
    }

    bool Terminal::supports_ansi() const noexcept
    {
        return ansi_enabled_;
    }

    void Terminal::clear()
    {
        if (output_ == nullptr)
        {
            return;
        }
        *output_ << "\x1b[2J\x1b[H";
        output_->flush();
    }

    void Terminal::enter_alternate_screen()
    {
        if (output_ == nullptr || alt_screen_)
        {
            return;
        }
        *output_ << "\x1b[?1049h";
        alt_screen_ = true;
        output_->flush();
    }

    void Terminal::leave_alternate_screen()
    {
        if (output_ == nullptr || !alt_screen_)
        {
            return;
        }
        *output_ << "\x1b[?1049l";
        alt_screen_ = false;
        output_->flush();
    }

    void Terminal::save_cursor()
    {
        if (output_ == nullptr)
            return;
        *output_ << "\x1b[s";
        output_->flush();
    }

    void Terminal::restore_cursor()
    {
        if (output_ == nullptr)
            return;
        *output_ << "\x1b[u";
        output_->flush();
    }

    void Terminal::move_cursor(Position position)
    {
        move_cursor(position.x, position.y);
    }

    void Terminal::move_cursor(std::uint32_t x, std::uint32_t y)
    {
        if (output_ == nullptr)
            return;
        *output_ << "\x1b[" << (y + 1) << ';' << (x + 1) << 'H';
        output_->flush();
    }

    void Terminal::hide_cursor()
    {
        if (output_ == nullptr || cursor_hidden_)
            return;
        *output_ << "\x1b[?25l";
        cursor_hidden_ = true;
        output_->flush();
    }

    void Terminal::show_cursor()
    {
        if (output_ == nullptr || !cursor_hidden_)
            return;
        *output_ << "\x1b[?25h";
        cursor_hidden_ = false;
        output_->flush();
    }

    void Terminal::set_mouse_tracking(bool enabled)
    {
        if (output_ == nullptr)
            return;
        *output_ << (enabled ? "\x1b[?1000h\x1b[?1006h" : "\x1b[?1000l\x1b[?1006l");
        output_->flush();
    }

    void Terminal::write(std::string_view text)
    {
        if (output_ == nullptr)
            return;
        *output_ << text;
        output_->flush();
    }

    void Terminal::present(const Renderer &renderer)
    {
        if (output_ == nullptr)
            return;
        clear();
        *output_ << renderer.render_to_string(ansi_enabled_);
        output_->flush();
    }

    InputEvent Terminal::read_event(std::istream &input)
    {
        const int first = input.get();
        if (first == std::char_traits<char>::eof())
        {
            throw InputError("input stream closed");
        }
        const unsigned char byte = static_cast<unsigned char>(first);
        InputEvent event{};

        if (byte == 27)
        {
            const int next = input.peek();
            if (next == '[' || next == 'O')
            {
                input.get();
                const int code = input.get();
                if (code == std::char_traits<char>::eof())
                {
                    throw InputError("incomplete escape sequence");
                }
                switch (static_cast<unsigned char>(code))
                {
                case 'A':
                    event.key = Key::Up;
                    break;
                case 'B':
                    event.key = Key::Down;
                    break;
                case 'C':
                    event.key = Key::Right;
                    break;
                case 'D':
                    event.key = Key::Left;
                    break;
                case 'H':
                    event.key = Key::Home;
                    break;
                case 'F':
                    event.key = Key::End;
                    break;
                case 'Z':
                    event.key = Key::Tab;
                    event.shift = true;
                    break;
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                {
                    const int suffix = input.get();
                    if (suffix == std::char_traits<char>::eof())
                    {
                        throw InputError("incomplete escape sequence");
                    }
                    switch (static_cast<unsigned char>(code))
                    {
                    case '1':
                        event.key = Key::Home;
                        break;
                    case '2':
                        event.key = Key::Insert;
                        break;
                    case '3':
                        event.key = Key::Delete;
                        break;
                    case '4':
                        event.key = Key::End;
                        break;
                    case '5':
                        event.key = Key::PageUp;
                        break;
                    case '6':
                        event.key = Key::PageDown;
                        break;
                    default:
                        break;
                    }
                    break;
                }
                default:
                    event.key = Key::Escape;
                    break;
                }
                event.kind = EventKind::Key;
                return event;
            }
            event.kind = EventKind::Key;
            event.key = Key::Escape;
            return event;
        }

        if (byte == '\r' || byte == '\n')
        {
            event.kind = EventKind::Key;
            event.key = Key::Enter;
            return event;
        }
        if (byte == '\t')
        {
            event.kind = EventKind::Key;
            event.key = Key::Tab;
            return event;
        }
        if (byte == 8 || byte == 127)
        {
            event.kind = EventKind::Key;
            event.key = Key::Backspace;
            return event;
        }
        if (byte >= 1 && byte <= 26)
        {
            event.kind = EventKind::Key;
            event.key = Key::Character;
            event.ctrl = true;
            event.character = static_cast<char32_t>('a' + byte - 1);
            return event;
        }

        event.kind = EventKind::Key;
        event.key = Key::Character;
        event.character = static_cast<char32_t>(byte);
        return event;
    }

} // namespace coramux
