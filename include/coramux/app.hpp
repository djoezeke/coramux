#ifndef CORAMUX_APP_HPP
#define CORAMUX_APP_HPP

#include <coramux/component.hpp>
#include <coramux/renderer.hpp>
#include <coramux/terminal.hpp>

#include <istream>
#include <memory>
#include <ostream>

namespace coramux
{
    /**
     * @class App
     * @brief Small event loop for rendering a component tree.
     */
    class App
    {
    public:
        explicit App(std::unique_ptr<Component> root = {});

        void set_root(std::unique_ptr<Component> root);
        [[nodiscard]] Component *root() noexcept;
        [[nodiscard]] const Component *root() const noexcept;

        void request_exit(int code = 0) noexcept;
        [[nodiscard]] int exit_code() const noexcept;

        int run(Terminal &terminal, std::istream &input, std::ostream &output);
        int run(Terminal &terminal);

    private:
        std::unique_ptr<Component> root_;
        bool running_ = false;
        int exit_code_ = 0;
    };

} // namespace coramux

#endif // CORAMUX_APP_HPP
