#include <coramux/text.hpp>

#include <algorithm>
#include <limits>

namespace coramux
{
    namespace
    {
        bool is_combining_mark(char32_t codepoint) noexcept
        {
            return (codepoint >= 0x0300 && codepoint <= 0x036F) ||
                   (codepoint >= 0x1AB0 && codepoint <= 0x1AFF) ||
                   (codepoint >= 0x1DC0 && codepoint <= 0x1DFF) ||
                   (codepoint >= 0x20D0 && codepoint <= 0x20FF) ||
                   (codepoint >= 0xFE20 && codepoint <= 0xFE2F);
        }

        bool is_wide(char32_t codepoint) noexcept
        {
            return (codepoint >= 0x1100 && codepoint <= 0x115F) ||
                   (codepoint >= 0x2329 && codepoint <= 0x232A) ||
                   (codepoint >= 0x2E80 && codepoint <= 0xA4CF && codepoint != 0x303F) ||
                   (codepoint >= 0xAC00 && codepoint <= 0xD7A3) ||
                   (codepoint >= 0xF900 && codepoint <= 0xFAFF) ||
                   (codepoint >= 0xFE10 && codepoint <= 0xFE19) ||
                   (codepoint >= 0xFE30 && codepoint <= 0xFE6F) ||
                   (codepoint >= 0xFF00 && codepoint <= 0xFF60) ||
                   (codepoint >= 0xFFE0 && codepoint <= 0xFFE6) ||
                   (codepoint >= 0x1F300 && codepoint <= 0x1FAFF);
        }
    } // namespace

    std::u32string utf8_to_u32(std::string_view text)
    {
        std::u32string out;
        for (std::size_t i = 0; i < text.size();)
        {
            const unsigned char lead = static_cast<unsigned char>(text[i]);
            if (lead < 0x80)
            {
                out.push_back(static_cast<char32_t>(lead));
                ++i;
            }
            else if ((lead >> 5) == 0x6 && i + 1 < text.size())
            {
                out.push_back((static_cast<char32_t>(lead & 0x1F) << 6) |
                              static_cast<char32_t>(static_cast<unsigned char>(text[i + 1]) & 0x3F));
                i += 2;
            }
            else if ((lead >> 4) == 0xE && i + 2 < text.size())
            {
                out.push_back((static_cast<char32_t>(lead & 0x0F) << 12) |
                              (static_cast<char32_t>(static_cast<unsigned char>(text[i + 1]) & 0x3F) << 6) |
                              static_cast<char32_t>(static_cast<unsigned char>(text[i + 2]) & 0x3F));
                i += 3;
            }
            else if ((lead >> 3) == 0x1E && i + 3 < text.size())
            {
                out.push_back((static_cast<char32_t>(lead & 0x07) << 18) |
                              (static_cast<char32_t>(static_cast<unsigned char>(text[i + 1]) & 0x3F) << 12) |
                              (static_cast<char32_t>(static_cast<unsigned char>(text[i + 2]) & 0x3F) << 6) |
                              static_cast<char32_t>(static_cast<unsigned char>(text[i + 3]) & 0x3F));
                i += 4;
            }
            else
            {
                out.push_back(U'?');
                ++i;
            }
        }
        return out;
    }

    std::string u32_to_utf8(std::u32string_view text)
    {
        std::string out;
        for (char32_t codepoint : text)
        {
            if (codepoint <= 0x7F)
            {
                out.push_back(static_cast<char>(codepoint));
            }
            else if (codepoint <= 0x7FF)
            {
                out.push_back(static_cast<char>(0xC0 | ((codepoint >> 6) & 0x1F)));
                out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
            }
            else if (codepoint <= 0xFFFF)
            {
                out.push_back(static_cast<char>(0xE0 | ((codepoint >> 12) & 0x0F)));
                out.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F)));
                out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
            }
            else
            {
                out.push_back(static_cast<char>(0xF0 | ((codepoint >> 18) & 0x07)));
                out.push_back(static_cast<char>(0x80 | ((codepoint >> 12) & 0x3F)));
                out.push_back(static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F)));
                out.push_back(static_cast<char>(0x80 | (codepoint & 0x3F)));
            }
        }
        return out;
    }

    std::size_t display_width(char32_t codepoint) noexcept
    {
        if (codepoint == 0 || codepoint == U'\n' || codepoint == U'\r')
        {
            return 0;
        }
        if (codepoint < 32 || (codepoint >= 0x7F && codepoint < 0xA0) || is_combining_mark(codepoint))
        {
            return 0;
        }
        return is_wide(codepoint) ? 2u : 1u;
    }

    std::size_t display_width(std::u32string_view text) noexcept
    {
        std::size_t total = 0;
        for (char32_t codepoint : text)
        {
            total += display_width(codepoint);
        }
        return total;
    }

    std::size_t display_width(std::string_view text)
    {
        return display_width(utf8_to_u32(text));
    }

    std::vector<std::string> wrap_text(std::string_view text, std::size_t width)
    {
        std::vector<std::string> lines;
        if (width == 0)
        {
            lines.emplace_back(text);
            return lines;
        }

        std::u32string current;
        std::size_t current_width = 0;
        const std::u32string decoded = utf8_to_u32(text);

        auto flush = [&]()
        {
            lines.push_back(u32_to_utf8(current));
            current.clear();
            current_width = 0;
        };

        for (char32_t codepoint : decoded)
        {
            if (codepoint == U'\n')
            {
                flush();
                continue;
            }

            const std::size_t next_width = display_width(codepoint);
            if (!current.empty() && current_width + next_width > width)
            {
                flush();
            }

            current.push_back(codepoint);
            current_width += next_width;
        }

        lines.push_back(u32_to_utf8(current));
        return lines;
    }
} // namespace coramux
