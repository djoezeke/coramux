#ifndef CORAMUX_COLOR_HPP
#define CORAMUX_COLOR_HPP

#include <cstdint>
#include <initializer_list>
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
        enum class Kind : std::uint8_t
        {
            Sgr,
            Foreground256,
            Background256,
            ForegroundRgb,
            BackgroundRgb
        };

        constexpr Color() = default;

        static constexpr Color sgr(int code) noexcept
        {
            Color color;
            color.kind_ = Kind::Sgr;
            color.code_ = code;
            return color;
        }

        static constexpr Color indexed(std::uint8_t index) noexcept
        {
            Color color;
            color.kind_ = Kind::Foreground256;
            color.code_ = index;
            return color;
        }

        static constexpr Color background_indexed(std::uint8_t index) noexcept
        {
            Color color;
            color.kind_ = Kind::Background256;
            color.code_ = index;
            return color;
        }

        static constexpr Color rgb(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
        {
            Color color;
            color.kind_ = Kind::ForegroundRgb;
            color.red_ = red;
            color.green_ = green;
            color.blue_ = blue;
            return color;
        }

        static constexpr Color background_rgb(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
        {
            Color color;
            color.kind_ = Kind::BackgroundRgb;
            color.red_ = red;
            color.green_ = green;
            color.blue_ = blue;
            return color;
        }

        [[nodiscard]] constexpr Kind kind() const noexcept
        {
            return kind_;
        }

        [[nodiscard]] constexpr int code() const noexcept
        {
            return code_;
        }

        [[nodiscard]] constexpr std::uint8_t red() const noexcept
        {
            return red_;
        }

        [[nodiscard]] constexpr std::uint8_t green() const noexcept
        {
            return green_;
        }

        [[nodiscard]] constexpr std::uint8_t blue() const noexcept
        {
            return blue_;
        }

        [[nodiscard]] std::string to_ansi_parameters() const;

        constexpr bool operator==(const Color &) const = default;

        static const Color Reset;
        static const Color Bold;
        static const Color Dim;
        static const Color Italic;
        static const Color Underline;
        static const Color Blink;
        static const Color Reverse;
        static const Color Hidden;
        static const Color Strike;

        static const Color Black;
        static const Color Red;
        static const Color Green;
        static const Color Yellow;
        static const Color Blue;
        static const Color Magenta;
        static const Color Cyan;
        static const Color White;
        static const Color Default;

        static const Color BgBlack;
        static const Color BgRed;
        static const Color BgGreen;
        static const Color BgYellow;
        static const Color BgBlue;
        static const Color BgMagenta;
        static const Color BgCyan;
        static const Color BgWhite;
        static const Color BgDefault;

    private:
        Kind kind_ = Kind::Sgr;
        int code_ = 0;
        std::uint8_t red_ = 0;
        std::uint8_t green_ = 0;
        std::uint8_t blue_ = 0;
    };

    /**
     * @brief Builds an ANSI escape sequence from a list of color/style codes.
     */
    [[nodiscard]] std::string ansi_sequence(std::initializer_list<Color> codes);

    /**
     * @brief Returns the ANSI reset sequence.
     */
    [[nodiscard]] inline std::string ansi_reset()
    {
        return "\x1b[0m";
    }

    std::ostream &bold(std::ostream &stream);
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

} // namespace coramux

#endif // CORAMUX_COLOR_HPP
