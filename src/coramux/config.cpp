#include <coramux/config.hpp>

#include <cctype>
#include <cstdlib>
#include <cstring>
#include <string>

#ifdef CORAMUX_IMPLEMENTATION

namespace coramux
{
    namespace
    {
        bool containsInsensitive(const char *value, const char *needle)
        {
            if (value == nullptr || needle == nullptr)
            {
                return false;
            }

            std::string haystack{value};
            std::string target{needle};

            for (char &ch : haystack)
            {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }

            for (char &ch : target)
            {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }

            return haystack.find(target) != std::string::npos;
        }

        bool envEnabled(const char *name)
        {
            const char *value = std::getenv(name);
            return value != nullptr && value[0] != '\0' && std::strcmp(value, "0") != 0 && std::strcmp(value, "false") != 0;
        }
    } // namespace

    TerminalCapabilities detectTerminalCapabilities() noexcept
    {
        TerminalCapabilities caps{};

#if defined(_WIN32)
        caps.ansi = envEnabled("WT_SESSION") || envEnabled("ANSICON") || envEnabled("ConEmuANSI") || envEnabled("TERM_PROGRAM");
#else
        caps.ansi = true;
#endif

        caps.trueColor = envEnabled("COLORTERM") && (containsInsensitive(std::getenv("COLORTERM"), "truecolor") ||
                                                     containsInsensitive(std::getenv("COLORTERM"), "24bit"));
        caps.color256 = true;
        caps.unicode = true;
        caps.alternateScreen = caps.ansi;
        caps.mouseTracking = caps.ansi;

        return caps;
    }

} // namespace coramux

#endif // CORAMUX_IMPLEMENTATION
