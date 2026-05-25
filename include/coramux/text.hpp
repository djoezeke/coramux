#ifndef CORAMUX_TEXT_HPP
#define CORAMUX_TEXT_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace coramux
{
    [[nodiscard]] std::u32string utf8_to_u32(std::string_view text);
    [[nodiscard]] std::string u32_to_utf8(std::u32string_view text);

    [[nodiscard]] std::size_t display_width(char32_t codepoint) noexcept;
    [[nodiscard]] std::size_t display_width(std::u32string_view text) noexcept;
    [[nodiscard]] std::size_t display_width(std::string_view text);

    [[nodiscard]] std::vector<std::string> wrap_text(std::string_view text, std::size_t width);
}

#endif // CORAMUX_TEXT_HPP
