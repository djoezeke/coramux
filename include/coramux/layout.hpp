#ifndef CORAMUX_LAYOUT_HPP
#define CORAMUX_LAYOUT_HPP

#include <cstddef>
#include <vector>

#include <coramux/rect.hpp>

namespace coramux
{

	enum class LayoutDirection
	{
		Horizontal,
		Vertical,
	};

	enum class LayoutAlign
	{
		Start,
		Center,
		End,
		Stretch,
	};

	struct Padding
	{
		int left = 0;
		int top = 0;
		int right = 0;
		int bottom = 0;
	};

	struct LayoutSlot
	{
		Rect frame{};
		std::size_t index = 0;
	};

	[[nodiscard]] Rect inset(const Rect &rect, const Padding &padding) noexcept;

	[[nodiscard]] Rect align(const Rect &bounds,
							 int width,
							 int height,
							 LayoutAlign horizontal = LayoutAlign::Stretch,
							 LayoutAlign vertical = LayoutAlign::Stretch) noexcept;

	[[nodiscard]] std::vector<Rect> split(const Rect &bounds,
										  std::size_t count,
										  LayoutDirection direction,
										  int gap = 0,
										  LayoutAlign align = LayoutAlign::Stretch) noexcept;

	class Layout
	{
	public:
		static Rect inset(const Rect &rect, const Padding &padding) noexcept;
		static Rect align(const Rect &bounds,
						  int width,
						  int height,
						  LayoutAlign horizontal = LayoutAlign::Stretch,
						  LayoutAlign vertical = LayoutAlign::Stretch) noexcept;
		static std::vector<Rect> split(const Rect &bounds,
									   std::size_t count,
									   LayoutDirection direction,
									   int gap = 0,
									   LayoutAlign align = LayoutAlign::Stretch) noexcept;
	};

} // namespace coramux

#endif // CORAMUX_LAYOUT_HPP
