#include <coramux/layout.hpp>

#include <algorithm>

#ifdef CORAMUX_IMPLEMENTATION

namespace coramux
{
    Rect inset(const Rect &rect, const Padding &padding) noexcept
    {
        const int width = std::max(0, rect.w - padding.left - padding.right);
        const int height = std::max(0, rect.h - padding.top - padding.bottom);
        return Rect{rect.x + padding.left, rect.y + padding.top, width, height};
    }

    Rect align(const Rect &bounds,
               int width,
               int height,
               LayoutAlign horizontal,
               LayoutAlign vertical) noexcept
    {
        width = std::max(0, std::min(width, bounds.w));
        height = std::max(0, std::min(height, bounds.h));

        int x = bounds.x;
        int y = bounds.y;

        switch (horizontal)
        {
        case LayoutAlign::Start:
            x = bounds.x;
            break;
        case LayoutAlign::Center:
            x = bounds.x + (bounds.w - width) / 2;
            break;
        case LayoutAlign::End:
            x = bounds.right() - width;
            break;
        case LayoutAlign::Stretch:
            width = bounds.w;
            break;
        }

        switch (vertical)
        {
        case LayoutAlign::Start:
            y = bounds.y;
            break;
        case LayoutAlign::Center:
            y = bounds.y + (bounds.h - height) / 2;
            break;
        case LayoutAlign::End:
            y = bounds.bottom() - height;
            break;
        case LayoutAlign::Stretch:
            height = bounds.h;
            break;
        }

        return Rect{x, y, width, height};
    }

    std::vector<Rect> split(const Rect &bounds,
                            std::size_t count,
                            LayoutDirection direction,
                            int gap,
                            LayoutAlign alignMode) noexcept
    {
        (void)alignMode;

        std::vector<Rect> result;
        result.reserve(count);

        if (count == 0 || bounds.empty())
        {
            return result;
        }

        if (direction == LayoutDirection::Horizontal)
        {
            const int totalGap = gap * static_cast<int>(count > 0 ? count - 1 : 0);
            const int available = std::max(0, bounds.w - totalGap);
            const int base = available / static_cast<int>(count);
            const int remainder = available % static_cast<int>(count);

            int currentX = bounds.x;
            for (std::size_t i = 0; i < count; ++i)
            {
                int width = base + (static_cast<int>(i) < remainder ? 1 : 0);
                result.push_back(Rect{currentX, bounds.y, width, bounds.h});
                currentX += width + gap;
            }
        }
        else
        {
            const int totalGap = gap * static_cast<int>(count > 0 ? count - 1 : 0);
            const int available = std::max(0, bounds.h - totalGap);
            const int base = available / static_cast<int>(count);
            const int remainder = available % static_cast<int>(count);

            int currentY = bounds.y;
            for (std::size_t i = 0; i < count; ++i)
            {
                int height = base + (static_cast<int>(i) < remainder ? 1 : 0);
                result.push_back(Rect{bounds.x, currentY, bounds.w, height});
                currentY += height + gap;
            }
        }

        return result;
    }

    Rect Layout::inset(const Rect &rect, const Padding &padding) noexcept { return coramux::inset(rect, padding); }

    Rect Layout::align(const Rect &bounds,
                       int width,
                       int height,
                       LayoutAlign horizontal,
                       LayoutAlign vertical) noexcept
    {
        return coramux::align(bounds, width, height, horizontal, vertical);
    }

    std::vector<Rect> Layout::split(const Rect &bounds,
                                    std::size_t count,
                                    LayoutDirection direction,
                                    int gap,
                                    LayoutAlign alignMode) noexcept
    {
        return coramux::split(bounds, count, direction, gap, alignMode);
    }

} // namespace coramux

#endif // CORAMUX_IMPLEMENTATION
