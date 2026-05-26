#include <coramux/surface.hpp>

#include <algorithm>
#include <ostream>
#include <sstream>

#ifdef CORAMUX_IMPLEMENTATION

namespace coramux
{
    namespace
    {
        std::string stylePrefix(const Surface::Cell &cell)
        {
            std::string result;
            if (cell.bold)
            {
                result += "\x1b[1m";
            }
            if (cell.italic)
            {
                result += "\x1b[3m";
            }
            if (cell.underline)
            {
                result += "\x1b[4m";
            }
            if (cell.inverse)
            {
                result += "\x1b[7m";
            }
            return result;
        }
    } // namespace

    Surface::Surface(const Rect &frame) : frame_(frame), cells_(static_cast<std::size_t>(std::max(0, frame.w * frame.h)))
    {
    }

    Surface::Surface(int width, int height) : Surface(Rect{0, 0, width, height}) {}

    void Surface::resize(int width, int height)
    {
        frame_.w = std::max(0, width);
        frame_.h = std::max(0, height);
        cells_.assign(static_cast<std::size_t>(frame_.w * frame_.h), Cell{});
    }

    void Surface::clear(const Cell &cell)
    {
        std::fill(cells_.begin(), cells_.end(), cell);
    }

    void Surface::clear()
    {
        clear(Cell{});
    }

    int Surface::width() const noexcept { return frame_.w; }
    int Surface::height() const noexcept { return frame_.h; }
    Rect Surface::frame() const noexcept { return frame_; }

    std::size_t Surface::index(int x, int y) const
    {
        return static_cast<std::size_t>(y * frame_.w + x);
    }

    const Surface::Cell &Surface::cellAt(int x, int y) const
    {
        static const Cell emptyCell{};
        if (x < 0 || y < 0 || x >= frame_.w || y >= frame_.h || cells_.empty())
        {
            return emptyCell;
        }

        return cells_[index(x, y)];
    }

    void Surface::setCell(int x, int y, const Cell &cell)
    {
        if (x < 0 || y < 0 || x >= frame_.w || y >= frame_.h || cells_.empty())
        {
            return;
        }

        cells_[index(x, y)] = cell;
    }

    void Surface::drawText(int x,
                           int y,
                           std::string_view text,
                           const Color &foreground,
                           const Color &background,
                           bool bold,
                           bool italic,
                           bool underline)
    {
        for (std::size_t i = 0; i < text.size(); ++i)
        {
            setCell(x + static_cast<int>(i), y, Cell{std::string(1, text[i]), foreground, background, bold, italic, underline, false});
        }
    }

    void Surface::fill(const Rect &rect, const Cell &cell)
    {
        const int startX = std::max(0, rect.x);
        const int startY = std::max(0, rect.y);
        const int endX = std::min(frame_.w, rect.right());
        const int endY = std::min(frame_.h, rect.bottom());

        for (int y = startY; y < endY; ++y)
        {
            for (int x = startX; x < endX; ++x)
            {
                setCell(x, y, cell);
            }
        }
    }

    void Surface::drawBorder(const Rect &rect)
    {
        drawBorder(rect, Cell{});
    }

    void Surface::drawBorder(const Rect &rect,
                             const Cell &cell,
                             const std::string &horizontal,
                             const std::string &vertical,
                             const std::string &topLeft,
                             const std::string &topRight,
                             const std::string &bottomLeft,
                             const std::string &bottomRight)
    {
        if (rect.w <= 0 || rect.h <= 0)
        {
            return;
        }

        const int left = rect.x;
        const int top = rect.y;
        const int right = rect.right() - 1;
        const int bottom = rect.bottom() - 1;

        for (int x = left + 1; x < right; ++x)
        {
            setCell(x, top, Cell{horizontal, cell.foreground, cell.background, cell.bold, cell.italic, cell.underline, cell.inverse});
            setCell(x, bottom, Cell{horizontal, cell.foreground, cell.background, cell.bold, cell.italic, cell.underline, cell.inverse});
        }

        for (int y = top + 1; y < bottom; ++y)
        {
            setCell(left, y, Cell{vertical, cell.foreground, cell.background, cell.bold, cell.italic, cell.underline, cell.inverse});
            setCell(right, y, Cell{vertical, cell.foreground, cell.background, cell.bold, cell.italic, cell.underline, cell.inverse});
        }

        setCell(left, top, Cell{topLeft, cell.foreground, cell.background, cell.bold, cell.italic, cell.underline, cell.inverse});
        setCell(right, top, Cell{topRight, cell.foreground, cell.background, cell.bold, cell.italic, cell.underline, cell.inverse});
        setCell(left, bottom, Cell{bottomLeft, cell.foreground, cell.background, cell.bold, cell.italic, cell.underline, cell.inverse});
        setCell(right, bottom, Cell{bottomRight, cell.foreground, cell.background, cell.bold, cell.italic, cell.underline, cell.inverse});
    }

    std::string Surface::render() const
    {
        std::string output;
        output.reserve(static_cast<std::size_t>(frame_.w * frame_.h * 16));
        output += "\x1b[H";

        for (int y = 0; y < frame_.h; ++y)
        {
            for (int x = 0; x < frame_.w; ++x)
            {
                const Cell &cell = cellAt(x, y);
                output += cell.foreground.toAnsiForeground();
                output += cell.background.toAnsiBackground();
                output += stylePrefix(cell);
                output += cell.glyph;
                output += "\x1b[0m";
            }

            if (y + 1 < frame_.h)
            {
                output += '\n';
            }
        }

        return output;
    }

    void Surface::present(std::ostream &stream) const
    {
        stream << render();
    }

} // namespace coramux

#endif // CORAMUX_IMPLEMENTATION
