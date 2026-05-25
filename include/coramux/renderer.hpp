#ifndef CORAMUX_RENDERER_HPP
#define CORAMUX_RENDERER_HPP

#include <coramux/color.hpp>
#include <coramux/config.hpp>
#include <coramux/text.hpp>

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace coramux
{

    /**
     * @struct Style
     * @brief Text style and color attributes for a rendered cell.
     */
    struct Style
    {
        std::optional<Color> foreground;
        std::optional<Color> background;
        bool bold = false;
        bool dim = false;
        bool italic = false;
        bool underline = false;
        bool reverse = false;

        constexpr bool operator==(const Style &) const = default;
    };

    /**
     * @struct Cell
     * @brief A single rendered character cell.
     */
    struct Cell
    {
        char32_t glyph = U' ';
        Style style{};
    };

    /**
     * @class Renderer
     * @brief A tiny off-screen buffer used to compose terminal UI frames.
     */
    class Renderer
    {
    public:
        explicit Renderer(Size size = {80, 24});

        void resize(Size size);
        [[nodiscard]] Size size() const noexcept;

        void clear(char32_t fill = U' ');
        void set(Position pos, char32_t glyph, Style style = {});
        void draw_text(Position pos, std::string_view text, Style style = {});
        void draw_text_wrapped(Position pos, Size area, std::string_view text, Style style = {});
        void fill(Rect rect, char32_t glyph = U' ', Style style = {});
        void draw_box(Rect rect, BorderStyle border, Style style = {});

        [[nodiscard]] std::string render_to_string(bool use_ansi = true) const;

    private:
        Size size_{};
        std::vector<Cell> cells_;

        [[nodiscard]] std::size_t index(Position pos) const;
        [[nodiscard]] bool in_bounds(Position pos) const noexcept;
    };

} // namespace coramux

#endif // CORAMUX_RENDERER_HPP
