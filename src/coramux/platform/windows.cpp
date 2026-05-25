#include <coramux/terminal.hpp>

#ifdef _WIN32

#include <windows.h>

namespace coramux::detail
{
    Size terminal_size()
    {
        CONSOLE_SCREEN_BUFFER_INFO info{};
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        if (handle != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(handle, &info))
        {
            const auto width = static_cast<std::uint32_t>(info.srWindow.Right - info.srWindow.Left + 1);
            const auto height = static_cast<std::uint32_t>(info.srWindow.Bottom - info.srWindow.Top + 1);
            return {width, height};
        }
        return {80, 24};
    }

    bool enable_virtual_terminal()
    {
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        if (handle == INVALID_HANDLE_VALUE)
        {
            return false;
        }

        DWORD mode = 0;
        if (!GetConsoleMode(handle, &mode))
        {
            return false;
        }

        mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        if (!SetConsoleMode(handle, mode))
        {
            return false;
        }

        return true;
    }
} // namespace coramux::detail

#endif // _WIN32
