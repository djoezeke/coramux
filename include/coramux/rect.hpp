#ifndef CORAMUX_RECT_HPP
#define CORAMUX_RECT_HPP

#include <algorithm>
#include <tuple>

namespace coramux
{

    /**
     * @struct Rect
     * @brief Represents a rectangular region.
     */
    struct Rect
    {
        int x = 0;
        int y = 0;
        int w = 0;
        int h = 0;

        constexpr Rect() noexcept = default;
        constexpr Rect(int x_, int y_, int width_, int height_) noexcept
            : x(x_), y(y_), w(width_), h(height_)
        {
        }

        [[nodiscard]] constexpr int left() const noexcept { return x; }
        [[nodiscard]] constexpr int top() const noexcept { return y; }
        [[nodiscard]] constexpr int right() const noexcept { return x + w; }
        [[nodiscard]] constexpr int bottom() const noexcept { return y + h; }
        [[nodiscard]] constexpr int width() const noexcept { return w; }
        [[nodiscard]] constexpr int height() const noexcept { return h; }
        [[nodiscard]] constexpr int centerx() const noexcept { return x + (w / 2); }
        [[nodiscard]] constexpr int centery() const noexcept { return y + (h / 2); }

        [[nodiscard]] constexpr std::tuple<int, int> size() const noexcept { return {w, h}; }
        [[nodiscard]] constexpr std::tuple<int, int> topleft() const noexcept { return {x, y}; }
        [[nodiscard]] constexpr std::tuple<int, int> topright() const noexcept { return {right(), y}; }
        [[nodiscard]] constexpr std::tuple<int, int> bottomleft() const noexcept { return {x, bottom()}; }
        [[nodiscard]] constexpr std::tuple<int, int> bottomright() const noexcept { return {right(), bottom()}; }
        [[nodiscard]] constexpr std::tuple<int, int> midtop() const noexcept { return {centerx(), y}; }
        [[nodiscard]] constexpr std::tuple<int, int> midleft() const noexcept { return {x, centery()}; }
        [[nodiscard]] constexpr std::tuple<int, int> midbottom() const noexcept { return {centerx(), bottom()}; }
        [[nodiscard]] constexpr std::tuple<int, int> midright() const noexcept { return {right(), centery()}; }

        [[nodiscard]] constexpr bool contains(int px, int py) const noexcept
        {
            return px >= x && py >= y && px < right() && py < bottom();
        }

        [[nodiscard]] constexpr bool empty() const noexcept { return w <= 0 || h <= 0; }
    };

    [[nodiscard]] constexpr bool operator==(const Rect &lhs, const Rect &rhs) noexcept;
    [[nodiscard]] constexpr bool operator!=(const Rect &lhs, const Rect &rhs) noexcept;

} // namespace coramux

#endif // CORAMUX_RECT_HPP