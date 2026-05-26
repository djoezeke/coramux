#ifndef CORAMUX_COLOR_HPP
#define CORAMUX_COLOR_HPP

#include <cstdint>
#include <ostream>
#include <string>

#include <coramux/config.hpp>

namespace coramux
{

    /**
     * @class Color
     * @brief ANSI color value supporting named, 256-color, and true-color output.
     */
    class Color
    {
    public:
        enum Palette : std::uint8_t
        {
            Default,
            Indexed,
            TrueColor,
        };

        constexpr Color() noexcept = default;
        constexpr Color(Palette kind,
                        std::uint8_t red,
                        std::uint8_t green,
                        std::uint8_t blue,
                        std::uint8_t alpha = 255,
                        std::uint8_t index = 0) noexcept;

        [[nodiscard]] constexpr Palette palette() const noexcept;
        [[nodiscard]] constexpr std::uint8_t red() const noexcept;
        [[nodiscard]] constexpr std::uint8_t green() const noexcept;
        [[nodiscard]] constexpr std::uint8_t blue() const noexcept;
        [[nodiscard]] constexpr std::uint8_t alpha() const noexcept;
        [[nodiscard]] constexpr std::uint8_t index() const noexcept;

        [[nodiscard]] std::string toAnsiForeground() const;
        [[nodiscard]] std::string toAnsiBackground() const;

        friend constexpr bool operator==(const Color &lhs, const Color &rhs) noexcept;
        friend constexpr bool operator!=(const Color &lhs, const Color &rhs) noexcept;

    private:
        Palette palette_ = Palette::Default;

        std::uint8_t red_ = 0;
        std::uint8_t blue_ = 0;
        std::uint8_t green_ = 0;
        std::uint8_t alpha_ = 0;
        std::uint8_t index_ = 0;
    };

    Color RGB(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255);
    Color RGBA(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha);
    Color Index(uint8_t index);

    Color HSV(uint8_t hue, uint8_t saturation, uint8_t value);
    Color HSVA(uint8_t hue, uint8_t saturation, uint8_t value, uint8_t alpha);

    std::ostream &
    bold(std::ostream &stream);
    std::ostream &dark(std::ostream &stream);
    std::ostream &crossed(std::ostream &stream);
    std::ostream &italic(std::ostream &stream);
    std::ostream &underline(std::ostream &stream);
    std::ostream &blink(std::ostream &stream);
    std::ostream &reverse(std::ostream &stream);
    std::ostream &concealed(std::ostream &stream);

    std::ostream &red(std::ostream &stream);
    std::ostream &green(std::ostream &stream);
    std::ostream &yellow(std::ostream &stream);
    std::ostream &blue(std::ostream &stream);
    std::ostream &magenta(std::ostream &stream);
    std::ostream &cyan(std::ostream &stream);
    std::ostream &white(std::ostream &stream);
    std::ostream &reset(std::ostream &stream);

    inline namespace literals
    {
        Color operator""_rgb(unsigned long long int color);

    } // namespace literals

} // namespace coramux

#endif // CORAMUX_COLOR_HPP
