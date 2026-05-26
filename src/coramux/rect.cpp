#include <coramux/rect.hpp>

#ifdef CORAMUX_IMPLEMENTATION

namespace coramux
{
    constexpr bool operator==(const Rect &lhs, const Rect &rhs) noexcept { return lhs.x == rhs.x && lhs.y == rhs.y && lhs.w == rhs.w && lhs.h == rhs.h; }

    constexpr bool operator!=(const Rect &lhs, const Rect &rhs) noexcept { return !(lhs == rhs); }

} // namespace coramux

#endif // CORAMUX_IMPLEMENTATION
