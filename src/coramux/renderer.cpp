#include <coramux/renderer.hpp>

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string_view>

namespace coramux
{
    namespace
    {
        std::string style_sequence(const Style &style)
        {
            std::vector<Color> codes;
            if (style.bold)
            {
                codes.push_back(Color::Bold);
            }
            if (style.dim)
            {
                codes.push_back(Color::Dim);
            }
            if (style.italic)
            {
                codes.push_back(Color::Italic);
            }
            if (style.underline)
            {
                codes.push_back(Color::Underline);
            }
            if (style.reverse)
            {
                codes.push_back(Color::Reverse);
            }
            if (style.foreground.has_value())
            {
                codes.push_back(*style.foreground);
            }
            if (style.background.has_value())
            {
                codes.push_back(*style.background);
            }
            if (codes.empty())
            {
                return {};
            }
            std::string sequence = "\x1b[";
            for (std::size_t i = 0; i < codes.size(); ++i)
            {
                if (i > 0)
                {
                    sequence.push_back(';');
                }
                sequence += codes[i].to_ansi_parameters();
            }
            sequence.push_back('m');
            return sequence;
        }

        bool style_is_default(const Style &style)
        {
            return !style.foreground.has_value() && !style.background.has_value() &&
                   !style.bold && !style.dim && !style.italic && !style.underline && !style.reverse;
        }

        struct BorderGlyphs
        {
            char32_t top_left;
            char32_t top_right;
            char32_t bottom_left;
            char32_t bottom_right;
            char32_t horizontal;
            char32_t vertical;
        };

        BorderGlyphs glyphs_for(BorderStyle style)
        {
            switch (style)
            {
            case BorderStyle::Double:
                return {U'╔', U'╗', U'╚', U'╝', U'═', U'║'};
            case BorderStyle::Rounded:
                return {U'╭', U'╮', U'╰', U'╯', U'─', U'│'};
            case BorderStyle::Bold:
                return {U'┏', U'┓', U'┗', U'┛', U'━', U'┃'};
            case BorderStyle::Dashed:
                return {U'+', U'+', U'+', U'+', U'-', U'|'};
            case BorderStyle::Single:
                return {U'┌', U'┐', U'└', U'┘', U'─', U'│'};
            case BorderStyle::None:
            default:
                return {U' ', U' ', U' ', U' ', U' ', U' '};
            }
        }
    } // namespace

    Renderer::Renderer(Size size)
        : size_(size), cells_(static_cast<std::size_t>(size.width) * static_cast<std::size_t>(size.height))
    {
        clear();
    }

    void Renderer::resize(Size size)
    {
        size_ = size;
        cells_.assign(static_cast<std::size_t>(size.width) * static_cast<std::size_t>(size.height), Cell{});
        clear();
    }

    Size Renderer::size() const noexcept
    {
        return size_;
    }

    void Renderer::clear(char32_t fill)
    {
        for (auto &cell : cells_)
        {
            cell.glyph = fill;
            cell.style = {};
        }
    }

    std::size_t Renderer::index(Position pos) const
    {
        return static_cast<std::size_t>(pos.y) * static_cast<std::size_t>(size_.width) + static_cast<std::size_t>(pos.x);
    }

    bool Renderer::in_bounds(Position pos) const noexcept
    {
        return pos.x < size_.width && pos.y < size_.height;
    }

    void Renderer::set(Position pos, char32_t glyph, Style style)
    {
        if (!in_bounds(pos) || cells_.empty())
        {
            return;
        }
        cells_[index(pos)] = Cell{glyph, style};
    }

    void Renderer::draw_text(Position pos, std::string_view text, Style style)
    {
        const std::u32string glyphs = utf8_to_u32(text);
        std::uint32_t x = pos.x;
        std::uint32_t y = pos.y;
        for (char32_t glyph : glyphs)
        {
            if (glyph == U'\n')
            {
                x = pos.x;
                ++y;
                if (y >= size_.height)
                {
                    break;
                }
                continue;
            }

            const std::size_t width = display_width(glyph);
            if (width == 0)
            {
                continue;
            }

            if (x >= size_.width || y >= size_.height)
            {
                break;
            }
            if (x + static_cast<std::uint32_t>(width) > size_.width)
            {
                break;
            }

            set(Position{x, y}, glyph, style);
            for (std::size_t pad = 1; pad < width; ++pad)
            {
                if (x + static_cast<std::uint32_t>(pad) < size_.width)
                {
                    set(Position{x + static_cast<std::uint32_t>(pad), y}, U' ', style);
                }
            }
            x += static_cast<std::uint32_t>(width);
        }
    }

    void Renderer::draw_text_wrapped(Position pos, Size area, std::string_view text, Style style)
    {
        if (area.width == 0 || area.height == 0)
        {
            return;
        }

        const auto lines = wrap_text(text, area.width);
        const std::size_t max_lines = std::min<std::size_t>(lines.size(), area.height);
        for (std::size_t i = 0; i < max_lines; ++i)
        {
            draw_text(Position{pos.x, pos.y + static_cast<std::uint32_t>(i)}, lines[i], style);
        }
    }

    void Renderer::fill(Rect rect, char32_t glyph, Style style)
    {
        const std::uint32_t x_end = std::min(rect.right(), size_.width);
        const std::uint32_t y_end = std::min(rect.bottom(), size_.height);
        for (std::uint32_t y = rect.pos.y; y < y_end; ++y)
        {
            for (std::uint32_t x = rect.pos.x; x < x_end; ++x)
            {
                set(Position{x, y}, glyph, style);
            }
        }
    }

    void Renderer::draw_box(Rect rect, BorderStyle border, Style style)
    {
        if (border == BorderStyle::None || rect.size.width == 0 || rect.size.height == 0)
        {
            return;
        }

        const auto glyphs = glyphs_for(border);
        const std::uint32_t left = rect.pos.x;
        const std::uint32_t top = rect.pos.y;
        const std::uint32_t right = rect.right() - 1;
        const std::uint32_t bottom = rect.bottom() - 1;

        for (std::uint32_t x = left + 1; x < right; ++x)
        {
            set(Position{x, top}, glyphs.horizontal, style);
            set(Position{x, bottom}, glyphs.horizontal, style);
        }
        for (std::uint32_t y = top + 1; y < bottom; ++y)
        {
            set(Position{left, y}, glyphs.vertical, style);
            set(Position{right, y}, glyphs.vertical, style);
        }
        set(Position{left, top}, glyphs.top_left, style);
        set(Position{right, top}, glyphs.top_right, style);
        set(Position{left, bottom}, glyphs.bottom_left, style);
        set(Position{right, bottom}, glyphs.bottom_right, style);
    }

    std::string Renderer::render_to_string(bool use_ansi) const
    {
        std::string out;
        Style active_style{};
        bool active = false;

        for (std::uint32_t y = 0; y < size_.height; ++y)
        {
            for (std::uint32_t x = 0; x < size_.width; ++x)
            {
                const Cell &cell = cells_[static_cast<std::size_t>(y) * static_cast<std::size_t>(size_.width) + x];
                if (use_ansi)
                {
                    if (!active || !(cell.style == active_style))
                    {
                        if (active && !style_is_default(active_style))
                        {
                            out += ansi_reset();
                        }
                        const std::string sequence = style_sequence(cell.style);
                        if (!sequence.empty())
                        {
                            out += sequence;
                            active = true;
                            active_style = cell.style;
                        }
                        else
                        {
                            active = false;
                            active_style = {};
                        }
                    }
                }
                out += u32_to_utf8(std::u32string(1, cell.glyph));
            }
            if (use_ansi && active && !style_is_default(active_style))
            {
                out += ansi_reset();
                active = false;
            }
            if (y + 1 < size_.height)
            {
                out.push_back('\n');
            }
        }

        if (use_ansi)
        {
            out += ansi_reset();
        }

        return out;
    }

} // namespace coramux
