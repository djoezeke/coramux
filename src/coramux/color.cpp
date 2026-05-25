#include <coramux/color.hpp>

#include <ostream>
#include <string>

namespace coramux
{
    namespace
    {
        std::ostream &apply(std::ostream &stream, const Color &color)
        {
            return stream << ansi_sequence({color});
        }

        std::ostream &apply_raw(std::ostream &stream, const char *sequence)
        {
            return stream << sequence;
        }
    } // namespace

    std::string Color::to_ansi_parameters() const
    {
        switch (kind_)
        {
        case Kind::Sgr:
            return std::to_string(code_);
        case Kind::Foreground256:
            return "38;5;" + std::to_string(code_);
        case Kind::Background256:
            return "48;5;" + std::to_string(code_);
        case Kind::ForegroundRgb:
            return "38;2;" + std::to_string(red_) + ";" + std::to_string(green_) + ";" + std::to_string(blue_);
        case Kind::BackgroundRgb:
            return "48;2;" + std::to_string(red_) + ";" + std::to_string(green_) + ";" + std::to_string(blue_);
        }
        return "0";
    }

    std::string ansi_sequence(std::initializer_list<Color> codes)
    {
        std::string result = "\x1b[";
        bool first = true;
        for (const Color &code : codes)
        {
            if (!first)
            {
                result.push_back(';');
            }
            first = false;
            result += code.to_ansi_parameters();
        }
        result.push_back('m');
        return result;
    }

    // Define static color constants
    const Color Color::Reset = Color::sgr(0);
    const Color Color::Bold = Color::sgr(1);
    const Color Color::Dim = Color::sgr(2);
    const Color Color::Italic = Color::sgr(3);
    const Color Color::Underline = Color::sgr(4);
    const Color Color::Blink = Color::sgr(5);
    const Color Color::Reverse = Color::sgr(7);
    const Color Color::Hidden = Color::sgr(8);
    const Color Color::Strike = Color::sgr(9);

    const Color Color::Black = Color::sgr(30);
    const Color Color::Red = Color::sgr(31);
    const Color Color::Green = Color::sgr(32);
    const Color Color::Yellow = Color::sgr(33);
    const Color Color::Blue = Color::sgr(34);
    const Color Color::Magenta = Color::sgr(35);
    const Color Color::Cyan = Color::sgr(36);
    const Color Color::White = Color::sgr(37);
    const Color Color::Default = Color::sgr(39);

    const Color Color::BgBlack = Color::sgr(40);
    const Color Color::BgRed = Color::sgr(41);
    const Color Color::BgGreen = Color::sgr(42);
    const Color Color::BgYellow = Color::sgr(43);
    const Color Color::BgBlue = Color::sgr(44);
    const Color Color::BgMagenta = Color::sgr(45);
    const Color Color::BgCyan = Color::sgr(46);
    const Color Color::BgWhite = Color::sgr(47);
    const Color Color::BgDefault = Color::sgr(49);

    std::ostream &bold(std::ostream &stream)
    {
        return apply(stream, Color::Bold);
    }

    std::ostream &dark(std::ostream &stream)
    {
        return apply(stream, Color::Dim);
    }

    std::ostream &crossed(std::ostream &stream)
    {
        return apply_raw(stream, "\x1b[9m");
    }

    std::ostream &italic(std::ostream &stream)
    {
        return apply(stream, Color::Italic);
    }

    std::ostream &underline(std::ostream &stream)
    {
        return apply(stream, Color::Underline);
    }

    std::ostream &blink(std::ostream &stream)
    {
        return apply(stream, Color::Blink);
    }

    std::ostream &reverse(std::ostream &stream)
    {
        return apply(stream, Color::Reverse);
    }

    std::ostream &concealed(std::ostream &stream)
    {
        return apply(stream, Color::Hidden);
    }

    std::ostream &red(std::ostream &stream)
    {
        return apply(stream, Color::Red);
    }

    std::ostream &green(std::ostream &stream)
    {
        return apply(stream, Color::Green);
    }

    std::ostream &yellow(std::ostream &stream)
    {
        return apply(stream, Color::Yellow);
    }

    std::ostream &blue(std::ostream &stream)
    {
        return apply(stream, Color::Blue);
    }

    std::ostream &magenta(std::ostream &stream)
    {
        return apply(stream, Color::Magenta);
    }

    std::ostream &cyan(std::ostream &stream)
    {
        return apply(stream, Color::Cyan);
    }

    std::ostream &white(std::ostream &stream)
    {
        return apply(stream, Color::White);
    }

    std::ostream &reset(std::ostream &stream)
    {
        return apply_raw(stream, "\x1b[0m");
    }
} // namespace coramux
