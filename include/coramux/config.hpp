#ifndef CORAMUX_CONFIG_HPP
#define CORAMUX_CONFIG_HPP

#include <cstdint>

namespace coramux
{

    /**
     * @struct Size
     * @brief Represents a 2D size with width and height.
     */
    struct Size
    {
        uint32_t width = 0;
        uint32_t height = 0;

        constexpr Size() = default;
        constexpr Size(uint32_t w, uint32_t h) : width(w), height(h) {}

        bool operator==(const Size &other) const
        {
            return width == other.width && height == other.height;
        }
    };

    /**
     * @struct Position
     * @brief Represents a 2D position with x and y coordinates.
     */
    struct Position
    {
        uint32_t x = 0;
        uint32_t y = 0;

        constexpr Position() = default;
        constexpr Position(uint32_t px, uint32_t py) : x(px), y(py) {}

        bool operator==(const Position &other) const
        {
            return x == other.x && y == other.y;
        }
    };

    /**
     * @struct Rect
     * @brief Represents a rectangular region.
     */
    struct Rect
    {
        Position pos;
        Size size;

        constexpr Rect() = default;
        constexpr Rect(Position p, Size s) : pos(p), size(s) {}
        constexpr Rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h)
            : pos(x, y), size(w, h) {}

        uint32_t right() const { return pos.x + size.width; }
        uint32_t bottom() const { return pos.y + size.height; }

        bool contains(const Position &p) const
        {
            return p.x >= pos.x && p.x < right() &&
                   p.y >= pos.y && p.y < bottom();
        }
    };

    /**
     * @enum Alignment
     * @brief Defines text and content alignment.
     */
    enum class Alignment
    {
        Left,
        Center,
        Right,
        Top = Left,
        Middle = Center,
        Bottom = Right
    };

    /**
     * @enum BorderStyle
     * @brief Defines border drawing styles.
     */
    enum class BorderStyle
    {
        None,
        Single,
        Double,
        Rounded,
        Bold,
        Dashed
    };

    /**
     * @struct Margin
     * @brief Represents spacing around an element.
     */
    struct Margin
    {
        uint32_t top = 0;
        uint32_t right = 0;
        uint32_t bottom = 0;
        uint32_t left = 0;

        constexpr Margin() = default;
        constexpr Margin(uint32_t all)
            : top(all), right(all), bottom(all), left(all) {}
        constexpr Margin(uint32_t v, uint32_t h)
            : top(v), right(h), bottom(v), left(h) {}
        constexpr Margin(uint32_t t, uint32_t r, uint32_t b, uint32_t l)
            : top(t), right(r), bottom(b), left(l) {}

        uint32_t horizontal() const { return left + right; }
        uint32_t vertical() const { return top + bottom; }
    };

    /**
     * @struct Padding
     * @brief Represents internal spacing within an element.
     */
    struct Padding
    {
        uint32_t top = 0;
        uint32_t right = 0;
        uint32_t bottom = 0;
        uint32_t left = 0;

        constexpr Padding() = default;
        constexpr Padding(uint32_t all)
            : top(all), right(all), bottom(all), left(all) {}
        constexpr Padding(uint32_t v, uint32_t h)
            : top(v), right(h), bottom(v), left(h) {}
        constexpr Padding(uint32_t t, uint32_t r, uint32_t b, uint32_t l)
            : top(t), right(r), bottom(b), left(l) {}

        uint32_t horizontal() const { return left + right; }
        uint32_t vertical() const { return top + bottom; }
    };

} // namespace coramux

#endif // CORAMUX_CONFIG_HPP
