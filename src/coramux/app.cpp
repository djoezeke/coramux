#include <coramux/app.hpp>

#include <coramux/exceptions.hpp>

#include <iostream>
#include <utility>

namespace coramux
{
    App::App(std::unique_ptr<Component> root)
        : root_(std::move(root))
    {
    }

    void App::set_root(std::unique_ptr<Component> root)
    {
        root_ = std::move(root);
    }

    Component *App::root() noexcept
    {
        return root_.get();
    }

    const Component *App::root() const noexcept
    {
        return root_.get();
    }

    void App::request_exit(int code) noexcept
    {
        exit_code_ = code;
        running_ = false;
    }

    int App::exit_code() const noexcept
    {
        return exit_code_;
    }

    int App::run(Terminal &terminal, std::istream &input, std::ostream &output)
    {
        (void)output;
        if (!root_)
        {
            throw UnsupportedError("coramux::App requires a root component");
        }

        running_ = true;
        exit_code_ = 0;
        const auto cleanup = [&]()
        {
            terminal.set_mouse_tracking(false);
            terminal.show_cursor();
            terminal.leave_alternate_screen();
        };

        terminal.enter_alternate_screen();
        terminal.hide_cursor();
        terminal.set_mouse_tracking(true);

        try
        {
            Size last_size = terminal.size();
            root_->layout(Rect{Position{0, 0}, last_size});

            while (running_)
            {
                const Size terminal_size = terminal.size();
                if (!(terminal_size == last_size))
                {
                    last_size = terminal_size;
                    root_->layout(Rect{Position{0, 0}, terminal_size});
                    InputEvent resize_event{};
                    resize_event.kind = EventKind::Resize;
                    resize_event.size = terminal_size;
                    root_->handle_input(resize_event);
                }

                Renderer renderer(terminal_size);
                root_->render(renderer);
                terminal.present(renderer);

                const InputEvent event = terminal.read_event(input);
                if (event.key == Key::Escape || event.key == Key::Quit)
                {
                    running_ = false;
                    break;
                }
                if (!root_->handle_input(event) && event.kind == EventKind::Key && event.key == Key::Character && event.character == U'q')
                {
                    running_ = false;
                }
            }
        }
        catch (...)
        {
            cleanup();
            throw;
        }

        cleanup();
        return exit_code_;
    }

    int App::run(Terminal &terminal)
    {
        return run(terminal, std::cin, std::cout);
    }

} // namespace coramux
