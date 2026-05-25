#include <coramux/terminal.hpp>

#if !defined(_WIN32)

#include <sys/ioctl.h>
#include <unistd.h>

namespace coramux::detail
{
    Size terminal_size()
    {
        winsize ws{};
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0 && ws.ws_row > 0)
        {
            return {static_cast<std::uint32_t>(ws.ws_col), static_cast<std::uint32_t>(ws.ws_row)};
        }
        return {80, 24};
    }

    bool enable_virtual_terminal()
    {
        return true;
    }
} // namespace coramux::detail

#endif // !_WIN32
