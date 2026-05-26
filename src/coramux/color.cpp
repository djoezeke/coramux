#include <coramux/color.hpp>

#include <array>
#include <cmath>
#include <cstdio>
#include <iomanip>
#include <sstream>

#ifdef CORAMUX_IMPLEMENTATION

namespace coramux
{
	namespace
	{
		std::string ansiCode(const char *code)
		{
			return std::string{"\x1b["} + code + "m";
		}

		std::string ansiRgbPrefix(bool foreground)
		{
			return foreground ? "\x1b[38;2;" : "\x1b[48;2;";
		}

		std::string ansiIndexedPrefix(bool foreground)
		{
			return foreground ? "\x1b[38;5;" : "\x1b[48;5;";
		}

		std::string toString(std::uint8_t value)
		{
			return std::to_string(static_cast<unsigned int>(value));
		}
	} // namespace

	constexpr Color::Color(Palette kind,
						   std::uint8_t redValue,
						   std::uint8_t greenValue,
						   std::uint8_t blueValue,
						   std::uint8_t alphaValue,
						   std::uint8_t indexValue) noexcept
		: palette_(kind), red_(redValue), green_(greenValue), blue_(blueValue), alpha_(alphaValue), index_(indexValue)
	{
	}

	constexpr Color::Palette Color::palette() const noexcept { return palette_; }
	constexpr std::uint8_t Color::red() const noexcept { return red_; }
	constexpr std::uint8_t Color::green() const noexcept { return green_; }
	constexpr std::uint8_t Color::blue() const noexcept { return blue_; }
	constexpr std::uint8_t Color::alpha() const noexcept { return alpha_; }
	constexpr std::uint8_t Color::index() const noexcept { return index_; }

	std::string Color::toAnsiForeground() const
	{
		switch (palette_)
		{
		case Palette::Default:
			return "\x1b[39m";
		case Palette::Indexed:
			return ansiIndexedPrefix(true) + toString(index_) + "m";
		case Palette::TrueColor:
			return ansiRgbPrefix(true) + toString(red_) + ';' + toString(green_) + ';' + toString(blue_) + "m";
		}

		return "\x1b[39m";
	}

	std::string Color::toAnsiBackground() const
	{
		switch (palette_)
		{
		case Palette::Default:
			return "\x1b[49m";
		case Palette::Indexed:
			return ansiIndexedPrefix(false) + toString(index_) + "m";
		case Palette::TrueColor:
			return ansiRgbPrefix(false) + toString(red_) + ';' + toString(green_) + ';' + toString(blue_) + "m";
		}

		return "\x1b[49m";
	}

	constexpr bool operator==(const Color &lhs, const Color &rhs) noexcept
	{
		return lhs.palette_ == rhs.palette_ && lhs.red_ == rhs.red_ && lhs.green_ == rhs.green_ && lhs.blue_ == rhs.blue_ &&
			   lhs.alpha_ == rhs.alpha_ && lhs.index_ == rhs.index_;
	}

	constexpr bool operator!=(const Color &lhs, const Color &rhs) noexcept
	{
		return !(lhs == rhs);
	}

	Color RGB(std::uint8_t redValue, std::uint8_t greenValue, std::uint8_t blueValue, std::uint8_t alphaValue)
	{
		return Color{Color::Palette::TrueColor, redValue, greenValue, blueValue, alphaValue};
	}

	Color RGBA(std::uint8_t redValue, std::uint8_t greenValue, std::uint8_t blueValue, std::uint8_t alphaValue)
	{
		return Color{Color::Palette::TrueColor, redValue, greenValue, blueValue, alphaValue};
	}

	Color Index(std::uint8_t indexValue)
	{
		return Color{Color::Palette::Indexed, 0, 0, 0, 255, indexValue};
	}

	Color HSV(std::uint8_t hue, std::uint8_t saturation, std::uint8_t value)
	{
		return HSVA(hue, saturation, value, 255);
	}

	Color HSVA(std::uint8_t hue, std::uint8_t saturation, std::uint8_t value, std::uint8_t alphaValue)
	{
		const float h = static_cast<float>(hue) / 255.0f * 360.0f;
		const float s = static_cast<float>(saturation) / 255.0f;
		const float v = static_cast<float>(value) / 255.0f;

		const float c = v * s;
		const float x = c * (1.0f - std::abs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
		const float m = v - c;

		float r = 0.0f;
		float g = 0.0f;
		float b = 0.0f;

		if (h < 60.0f)
		{
			r = c;
			g = x;
		}
		else if (h < 120.0f)
		{
			r = x;
			g = c;
		}
		else if (h < 180.0f)
		{
			g = c;
			b = x;
		}
		else if (h < 240.0f)
		{
			g = x;
			b = c;
		}
		else if (h < 300.0f)
		{
			r = x;
			b = c;
		}
		else
		{
			r = c;
			b = x;
		}

		return RGB(static_cast<std::uint8_t>((r + m) * 255.0f),
				   static_cast<std::uint8_t>((g + m) * 255.0f),
				   static_cast<std::uint8_t>((b + m) * 255.0f),
				   alphaValue);
	}

	std::ostream &bold(std::ostream &stream) { return stream << ansiCode("1"); }
	std::ostream &dark(std::ostream &stream) { return stream << ansiCode("2"); }
	std::ostream &crossed(std::ostream &stream) { return stream << ansiCode("9"); }
	std::ostream &italic(std::ostream &stream) { return stream << ansiCode("3"); }
	std::ostream &underline(std::ostream &stream) { return stream << ansiCode("4"); }
	std::ostream &blink(std::ostream &stream) { return stream << ansiCode("5"); }
	std::ostream &reverse(std::ostream &stream) { return stream << ansiCode("7"); }
	std::ostream &concealed(std::ostream &stream) { return stream << ansiCode("8"); }

	std::ostream &red(std::ostream &stream) { return stream << ansiCode("31"); }
	std::ostream &green(std::ostream &stream) { return stream << ansiCode("32"); }
	std::ostream &yellow(std::ostream &stream) { return stream << ansiCode("33"); }
	std::ostream &blue(std::ostream &stream) { return stream << ansiCode("34"); }
	std::ostream &magenta(std::ostream &stream) { return stream << ansiCode("35"); }
	std::ostream &cyan(std::ostream &stream) { return stream << ansiCode("36"); }
	std::ostream &white(std::ostream &stream) { return stream << ansiCode("37"); }
	std::ostream &reset(std::ostream &stream) { return stream << ansiCode("0"); }

	inline namespace literals
	{
		Color operator""_rgb(unsigned long long int color)
		{
			return RGB(static_cast<std::uint8_t>((color >> 16) & 0xFFull),
					   static_cast<std::uint8_t>((color >> 8) & 0xFFull),
					   static_cast<std::uint8_t>(color & 0xFFull));
		}

	} // namespace literals

} // namespace coramux

#endif // CORAMUX_IMPLEMENTATION
