#ifndef CORAMUX_EXCEPTIONS_HPP
#define CORAMUX_EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

namespace coramux
{
#ifndef CORAMUX_NO_EXCEPTIONS

    /**
     * @class Error
     * @brief Base exception type for coramux failures.
     */
    class Error : public std::runtime_error
    {
    public:
        explicit Error(const std::string &message)
            : std::runtime_error(message) {};
    };

    /**
     * @class RenderError
     * @brief Exception thrown when rendering fails.
     */
    class RenderError : public Error
    {
    public:
        explicit RenderError(const std::string &message)
            : Error(message) {};
    };

    /**
     * @class InputError
     * @brief Exception thrown when input decoding fails.
     */
    class InputError : public Error
    {
    public:
        explicit InputError(const std::string &message)
            : Error(message) {};
    };

    /**
     * @class TerminalError
     * @brief Exception thrown when terminal control is unavailable.
     */
    class TerminalError : public Error
    {
    public:
        explicit TerminalError(const std::string &message)
            : Error(message) {};
    };

    /**
     * @class UnsupportedError
     * @brief Exception thrown when a requested feature is not supported.
     */
    class UnsupportedError : public Error
    {
    public:
        explicit UnsupportedError(const std::string &message)
            : Error(message) {};
    };

    /**
     * @class QuitRequested
     * @brief Exception used to break out of a running UI loop.
     */
    class QuitRequested : public Error
    {
    public:
        explicit QuitRequested(const std::string &message = "quit requested")
            : Error(message) {};
    };

#endif // CORAMUX_NO_EXCEPTIONS

} // namespace coramux

#endif // CORAMUX_EXCEPTIONS_HPP
