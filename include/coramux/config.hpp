#ifndef CORAMUX_CONFIG_HPP
#define CORAMUX_CONFIG_HPP

#define CORAMUX_IMPLEMENTATION

#include <cstdint>

namespace coramux
{

    struct TerminalCapabilities
    {
        bool ansi = true;
        bool unicode = true;
        bool trueColor = false;
        bool color256 = true;
        bool alternateScreen = true;
        bool mouseTracking = true;
    };

    [[nodiscard]] TerminalCapabilities detectTerminalCapabilities() noexcept;

} // namespace coramux

#endif // CORAMUX_CONFIG_HPP
