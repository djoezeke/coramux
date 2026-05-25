#ifndef CORAMUX_COMPONENT_HPP
#define CORAMUX_COMPONENT_HPP

#include <coramux/config.hpp>
#include <coramux/renderer.hpp>
#include <coramux/terminal.hpp>
#include <coramux/text.hpp>

#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace coramux
{
    /**
     * @enum Axis
     * @brief Layout direction for stacked containers.
     */
    enum class Axis
    {
        Vertical,
        Horizontal
    };

    /**
     * @class Component
     * @brief Base class for all renderable and interactive UI nodes.
     */
    class Component
    {
    public:
        virtual ~Component() = default;

        virtual void layout(Rect bounds);
        virtual void render(Renderer &renderer) const = 0;
        virtual bool handle_input(const InputEvent &event);
        virtual void on_focus_changed(bool focused);

        void set_focusable(bool focusable) noexcept;
        [[nodiscard]] bool is_focusable() const noexcept;
        void set_focused(bool focused);
        [[nodiscard]] bool is_focused() const noexcept;

        [[nodiscard]] Rect bounds() const noexcept;

    protected:
        Rect bounds_{};

    private:
        bool focusable_ = false;
        bool focused_ = false;
    };

    /**
     * @class Text
     * @brief A text label with alignment and style.
     */
    class Text final : public Component
    {
    public:
        explicit Text(std::string text = {}, Style style = {});

        void set_text(std::string text);
        void set_style(Style style);
        void set_horizontal_alignment(Alignment alignment);
        void set_vertical_alignment(Alignment alignment);

        [[nodiscard]] const std::string &text() const noexcept;
        [[nodiscard]] const Style &style() const noexcept;

        void render(Renderer &renderer) const override;

    private:
        std::string text_;
        Style style_{};
        Alignment horizontal_alignment_ = Alignment::Left;
        Alignment vertical_alignment_ = Alignment::Top;
    };

    /**
     * @class ProgressBar
     * @brief A compact progress indicator.
     */
    class ProgressBar final : public Component
    {
    public:
        explicit ProgressBar(double value = 0.0, Style style = {});

        void set_value(double value);
        [[nodiscard]] double value() const noexcept;
        void set_style(Style style);
        [[nodiscard]] const Style &style() const noexcept;

        void render(Renderer &renderer) const override;

    private:
        double value_ = 0.0;
        Style style_{};
    };

    /**
     * @class Button
     * @brief A focusable action button with optional callback.
     */
    class Button final : public Component
    {
    public:
        explicit Button(std::string label = {}, std::function<void()> on_press = {});

        void set_label(std::string label);
        [[nodiscard]] const std::string &label() const noexcept;

        void set_on_press(std::function<void()> on_press);

        void set_style(Style style);
        void set_focus_style(Style style);

        void render(Renderer &renderer) const override;
        bool handle_input(const InputEvent &event) override;

    private:
        std::string label_;
        std::function<void()> on_press_;
        Style style_{};
        Style focus_style_{};
    };

    /**
     * @class Stack
     * @brief A simple vertical or horizontal layout container.
     */
    class Stack final : public Component
    {
    public:
        static constexpr std::size_t no_focus = std::numeric_limits<std::size_t>::max();

        explicit Stack(Axis axis = Axis::Vertical, Padding padding = {}, std::uint32_t gap = 0);

        void add(std::unique_ptr<Component> child);
        [[nodiscard]] std::vector<std::unique_ptr<Component>> &children() noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<Component>> &children() const noexcept;

        bool focus_next();
        bool focus_previous();
        [[nodiscard]] std::size_t focused_index() const noexcept;

        void layout(Rect bounds) override;
        void render(Renderer &renderer) const override;
        bool handle_input(const InputEvent &event) override;

    private:
        Axis axis_ = Axis::Vertical;
        Padding padding_{};
        std::uint32_t gap_ = 0;
        std::vector<std::unique_ptr<Component>> children_;
        std::size_t focused_index_ = no_focus;

        void update_focus(std::size_t index);
        [[nodiscard]] bool can_focus(std::size_t index) const;
    };

    /**
     * @class TextInput
     * @brief A single-line editable text field.
     */
    class TextInput final : public Component
    {
    public:
        explicit TextInput(std::string label = {}, std::string value = {}, std::size_t max_length = 256);

        void set_label(std::string label);
        void set_placeholder(std::string placeholder);
        void set_value(std::string value);

        [[nodiscard]] const std::string &label() const noexcept;
        [[nodiscard]] const std::string &value() const noexcept;

        void set_style(Style style);
        void set_focus_style(Style style);

        void render(Renderer &renderer) const override;
        bool handle_input(const InputEvent &event) override;

    private:
        std::string label_;
        std::string value_;
        std::string placeholder_ = "type here";
        std::size_t cursor_ = 0;
        std::size_t max_length_ = 256;
        Style style_{};
        Style focus_style_{};
    };

    /**
     * @class Select
     * @brief A list of options where one can be selected.
     */
    class Select final : public Component
    {
    public:
        explicit Select(std::vector<std::string> options = {}, std::size_t selected = 0);

        void set_title(std::string title);
        void set_options(std::vector<std::string> options);
        [[nodiscard]] const std::vector<std::string> &options() const noexcept;

        void set_selected_index(std::size_t index);
        [[nodiscard]] std::size_t selected_index() const noexcept;
        [[nodiscard]] const std::string &selected_value() const;

        void set_style(Style style);
        void set_focus_style(Style style);

        void render(Renderer &renderer) const override;
        bool handle_input(const InputEvent &event) override;

    private:
        std::string title_ = "Select";
        std::vector<std::string> options_;
        std::size_t selected_ = 0;
        std::size_t active_ = 0;
        Style style_{};
        Style focus_style_{};
    };

    /**
     * @class List
     * @brief A focusable scrollable list with cursor navigation.
     */
    class List final : public Component
    {
    public:
        explicit List(std::vector<std::string> items = {});

        void set_title(std::string title);
        void set_items(std::vector<std::string> items);
        [[nodiscard]] const std::vector<std::string> &items() const noexcept;

        [[nodiscard]] std::size_t cursor_index() const noexcept;
        [[nodiscard]] const std::string &cursor_value() const;

        void set_style(Style style);
        void set_focus_style(Style style);

        void render(Renderer &renderer) const override;
        bool handle_input(const InputEvent &event) override;

    private:
        std::string title_ = "List";
        std::vector<std::string> items_;
        std::size_t cursor_ = 0;
        std::size_t offset_ = 0;
        Style style_{};
        Style focus_style_{};
    };

} // namespace coramux

#endif // CORAMUX_COMPONENT_HPP
