#ifndef CORAMUX_CANVAS_HPP
#define CORAMUX_CANVAS_HPP

#include <cstdint>
#include <initializer_list>
#include <ostream>
#include <string>

#include <coramux/config.hpp>
#include <coramux/surface.hpp>

namespace coramux
{

    class Canvas : public Surface
    {
    public:
        using Surface::Surface;
    };

} // namespace coramux

#endif // CORAMUX_CANVAS_HPP
