#ifndef CORAMUX_SURFACE_HPP
#define CORAMUX_SURFACE_HPP

#include <coramux/color.hpp>
#include <coramux/rect.hpp>
#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

namespace coramux
{

    class Surface
    {
    public:
        struct Cell
        {
            std::string glyph = " ";
            Color foreground{};
            Color background{};
            bool bold = false;
            bool italic = false;
            bool underline = false;
            bool inverse = false;
        };

        Surface() = default;
        explicit Surface(const Rect &frame);
        Surface(int width, int height);

        void resize(int width, int height);
        void clear();
        void clear(const Cell &cell);

        [[nodiscard]] int width() const noexcept;
        [[nodiscard]] int height() const noexcept;
        [[nodiscard]] Rect frame() const noexcept;

        [[nodiscard]] const Cell &cellAt(int x, int y) const;
        void setCell(int x, int y, const Cell &cell);

        void drawText(int x,
                      int y,
                      std::string_view text,
                      const Color &foreground = {},
                      const Color &background = {},
                      bool bold = false,
                      bool italic = false,
                      bool underline = false);

        void fill(const Rect &rect, const Cell &cell);
        void drawBorder(const Rect &rect);
        void drawBorder(const Rect &rect,
                        const Cell &cell,
                        const std::string &horizontal = "─",
                        const std::string &vertical = "│",
                        const std::string &topLeft = "┌",
                        const std::string &topRight = "┐",
                        const std::string &bottomLeft = "└",
                        const std::string &bottomRight = "┘");

        [[nodiscard]] std::string render() const;
        void present(std::ostream &stream) const;

    private:
        Rect frame_{};
        std::vector<Cell> cells_{};

        [[nodiscard]] std::size_t index(int x, int y) const;
    };

} // namespace coramux

#endif // CORAMUX_SURFACE_HPP