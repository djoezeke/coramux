#include <coramux/component.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <sstream>
#include <string_view>

namespace coramux
{
    namespace
    {
    } // namespace

    void Component::layout(Rect bounds)
    {
        bounds_ = bounds;
    }

    bool Component::handle_input(const InputEvent &)
    {
        return false;
    }

    void Component::on_focus_changed(bool)
    {
    }

    void Component::set_focusable(bool focusable) noexcept
    {
        focusable_ = focusable;
        if (!focusable_ && focused_)
        {
            focused_ = false;
            on_focus_changed(false);
        }
    }

    bool Component::is_focusable() const noexcept
    {
        return focusable_;
    }

    void Component::set_focused(bool focused)
    {
        if (!focusable_)
        {
            focused = false;
        }
        if (focused_ == focused)
        {
            return;
        }
        focused_ = focused;
        on_focus_changed(focused_);
    }

    bool Component::is_focused() const noexcept
    {
        return focused_;
    }

    Rect Component::bounds() const noexcept
    {
        return bounds_;
    }

    Text::Text(std::string text, Style style)
        : text_(std::move(text)), style_(style)
    {
    }

    void Text::set_text(std::string text)
    {
        text_ = std::move(text);
    }

    void Text::set_style(Style style)
    {
        style_ = style;
    }

    void Text::set_horizontal_alignment(Alignment alignment)
    {
        horizontal_alignment_ = alignment;
    }

    void Text::set_vertical_alignment(Alignment alignment)
    {
        vertical_alignment_ = alignment;
    }

    const std::string &Text::text() const noexcept
    {
        return text_;
    }

    const Style &Text::style() const noexcept
    {
        return style_;
    }

    void Text::render(Renderer &renderer) const
    {
        const auto lines = wrap_text(text_, bounds_.size.width);
        if (bounds_.size.width == 0 || bounds_.size.height == 0)
        {
            return;
        }

        std::size_t visible_lines = std::min<std::size_t>(lines.size(), bounds_.size.height);
        std::uint32_t start_y = bounds_.pos.y;
        if (vertical_alignment_ == Alignment::Middle && bounds_.size.height > visible_lines)
        {
            start_y += static_cast<std::uint32_t>((bounds_.size.height - visible_lines) / 2);
        }
        else if (vertical_alignment_ == Alignment::Bottom && bounds_.size.height > visible_lines)
        {
            start_y += static_cast<std::uint32_t>(bounds_.size.height - visible_lines);
        }

        for (std::size_t i = 0; i < visible_lines; ++i)
        {
            const auto line = lines[i];
            const std::size_t line_width = display_width(line);
            std::uint32_t start_x = bounds_.pos.x;
            if (horizontal_alignment_ == Alignment::Center && bounds_.size.width > line_width)
            {
                start_x += static_cast<std::uint32_t>((bounds_.size.width - line_width) / 2);
            }
            else if (horizontal_alignment_ == Alignment::Right && bounds_.size.width > line_width)
            {
                start_x += static_cast<std::uint32_t>(bounds_.size.width - line_width);
            }
            renderer.draw_text(Position{start_x, start_y + static_cast<std::uint32_t>(i)}, line, style_);
        }
    }

    ProgressBar::ProgressBar(double value, Style style)
        : value_(value), style_(style)
    {
    }

    void ProgressBar::set_value(double value)
    {
        value_ = std::clamp(value, 0.0, 1.0);
    }

    double ProgressBar::value() const noexcept
    {
        return value_;
    }

    void ProgressBar::set_style(Style style)
    {
        style_ = style;
    }

    const Style &ProgressBar::style() const noexcept
    {
        return style_;
    }

    void ProgressBar::render(Renderer &renderer) const
    {
        if (bounds_.size.width == 0 || bounds_.size.height == 0)
        {
            return;
        }

        const std::uint32_t width = bounds_.size.width;
        const std::uint32_t inner_width = width > 2 ? width - 2 : 0;
        const std::uint32_t filled = inner_width > 0 ? static_cast<std::uint32_t>(std::round(inner_width * std::clamp(value_, 0.0, 1.0))) : 0;
        std::string line = "[";
        for (std::uint32_t i = 0; i < inner_width; ++i)
        {
            line += i < filled ? "█" : "░";
        }
        line += "] ";
        const int percentage = static_cast<int>(std::round(std::clamp(value_, 0.0, 1.0) * 100.0));
        line += std::to_string(percentage);
        line += "%";
        renderer.draw_text(bounds_.pos, line, style_);
    }

    Stack::Stack(Axis axis, Padding padding, std::uint32_t gap)
        : axis_(axis), padding_(padding), gap_(gap)
    {
    }

    bool Stack::can_focus(std::size_t index) const
    {
        return index < children_.size() && children_[index] && children_[index]->is_focusable();
    }

    void Stack::update_focus(std::size_t index)
    {
        if (focused_index_ != no_focus && focused_index_ < children_.size() && children_[focused_index_])
        {
            children_[focused_index_]->set_focused(false);
        }

        if (can_focus(index))
        {
            focused_index_ = index;
            children_[focused_index_]->set_focused(true);
            return;
        }

        focused_index_ = no_focus;
    }

    void Stack::add(std::unique_ptr<Component> child)
    {
        const bool should_focus = (focused_index_ == no_focus) && child && child->is_focusable();
        children_.push_back(std::move(child));
        if (should_focus)
        {
            update_focus(children_.size() - 1);
        }
    }

    std::vector<std::unique_ptr<Component>> &Stack::children() noexcept
    {
        return children_;
    }

    const std::vector<std::unique_ptr<Component>> &Stack::children() const noexcept
    {
        return children_;
    }

    bool Stack::focus_next()
    {
        if (children_.empty())
        {
            return false;
        }

        const std::size_t count = children_.size();
        std::size_t start = focused_index_;
        if (start == no_focus)
        {
            start = count - 1;
        }

        for (std::size_t step = 1; step <= count; ++step)
        {
            const std::size_t idx = (start + step) % count;
            if (can_focus(idx))
            {
                update_focus(idx);
                return true;
            }
        }

        return false;
    }

    bool Stack::focus_previous()
    {
        if (children_.empty())
        {
            return false;
        }

        const std::size_t count = children_.size();
        std::size_t start = focused_index_;
        if (start == no_focus)
        {
            start = 0;
        }

        for (std::size_t step = 1; step <= count; ++step)
        {
            const std::size_t idx = (start + count - (step % count)) % count;
            if (can_focus(idx))
            {
                update_focus(idx);
                return true;
            }
        }

        return false;
    }

    std::size_t Stack::focused_index() const noexcept
    {
        return focused_index_;
    }

    void Stack::layout(Rect bounds)
    {
        Component::layout(bounds);

        if (children_.empty())
        {
            return;
        }

        const std::uint32_t inner_x = bounds_.pos.x + padding_.left;
        const std::uint32_t inner_y = bounds_.pos.y + padding_.top;
        const std::uint32_t inner_width = bounds_.size.width > padding_.horizontal() ? bounds_.size.width - padding_.horizontal() : 0;
        const std::uint32_t inner_height = bounds_.size.height > padding_.vertical() ? bounds_.size.height - padding_.vertical() : 0;
        const std::size_t count = children_.size();

        if (axis_ == Axis::Vertical)
        {
            const std::uint32_t total_gap = count > 0 ? gap_ * static_cast<std::uint32_t>(count - 1) : 0;
            const std::uint32_t available = inner_height > total_gap ? inner_height - total_gap : 0;
            const std::uint32_t base = count > 0 ? available / static_cast<std::uint32_t>(count) : 0;
            const std::uint32_t extra = count > 0 ? available % static_cast<std::uint32_t>(count) : 0;
            std::uint32_t current_y = inner_y;

            for (std::size_t i = 0; i < count; ++i)
            {
                const std::uint32_t height = base + (i < extra ? 1u : 0u);
                children_[i]->layout(Rect{Position{inner_x, current_y}, Size{inner_width, height}});
                current_y += height + gap_;
            }
        }
        else
        {
            const std::uint32_t total_gap = count > 0 ? gap_ * static_cast<std::uint32_t>(count - 1) : 0;
            const std::uint32_t available = inner_width > total_gap ? inner_width - total_gap : 0;
            const std::uint32_t base = count > 0 ? available / static_cast<std::uint32_t>(count) : 0;
            const std::uint32_t extra = count > 0 ? available % static_cast<std::uint32_t>(count) : 0;
            std::uint32_t current_x = inner_x;

            for (std::size_t i = 0; i < count; ++i)
            {
                const std::uint32_t width = base + (i < extra ? 1u : 0u);
                children_[i]->layout(Rect{Position{current_x, inner_y}, Size{width, inner_height}});
                current_x += width + gap_;
            }
        }
    }

    void Stack::render(Renderer &renderer) const
    {
        for (const auto &child : children_)
        {
            if (child)
            {
                child->render(renderer);
            }
        }
    }

    bool Stack::handle_input(const InputEvent &event)
    {
        if (event.kind == EventKind::Mouse && event.action == MouseAction::Press)
        {
            for (std::size_t i = children_.size(); i-- > 0;)
            {
                auto &child = children_[i];
                if (child && child->bounds().contains(event.position))
                {
                    if (child->is_focusable())
                    {
                        update_focus(i);
                    }
                    if (child->handle_input(event))
                    {
                        return true;
                    }
                }
            }
        }

        if (event.key == Key::Tab)
        {
            return event.shift ? focus_previous() : focus_next();
        }

        if (focused_index_ != no_focus && focused_index_ < children_.size())
        {
            auto &focused = children_[focused_index_];
            if (focused && focused->handle_input(event))
            {
                return true;
            }
        }

        for (auto it = children_.rbegin(); it != children_.rend(); ++it)
        {
            if (*it && (*it)->handle_input(event))
            {
                return true;
            }
        }
        return false;
    }

    TextInput::TextInput(std::string label, std::string value, std::size_t max_length)
        : label_(std::move(label)), value_(std::move(value)), cursor_(value_.size()), max_length_(max_length)
    {
        set_focusable(true);
        style_.foreground = Color::White;
        focus_style_.foreground = Color::Cyan;
        focus_style_.bold = true;
    }

    void TextInput::set_label(std::string label)
    {
        label_ = std::move(label);
    }

    void TextInput::set_placeholder(std::string placeholder)
    {
        placeholder_ = std::move(placeholder);
    }

    void TextInput::set_value(std::string value)
    {
        value_ = std::move(value);
        cursor_ = std::min(cursor_, utf8_to_u32(value_).size());
    }

    const std::string &TextInput::label() const noexcept
    {
        return label_;
    }

    const std::string &TextInput::value() const noexcept
    {
        return value_;
    }

    void TextInput::set_style(Style style)
    {
        style_ = style;
    }

    void TextInput::set_focus_style(Style style)
    {
        focus_style_ = style;
    }

    void TextInput::render(Renderer &renderer) const
    {
        if (bounds_.size.width == 0 || bounds_.size.height == 0)
        {
            return;
        }

        const Style active_style = is_focused() ? focus_style_ : style_;
        const std::string shown = value_.empty() ? placeholder_ : value_;
        const std::string prefix = label_.empty() ? "" : (label_ + ": ");
        std::string line = prefix + "[" + shown + "]";
        if (is_focused())
        {
            line += " _";
        }
        renderer.draw_text(bounds_.pos, line, active_style);
    }

    bool TextInput::handle_input(const InputEvent &event)
    {
        if (!is_focused())
        {
            return false;
        }

        auto value32 = utf8_to_u32(value_);
        cursor_ = std::min(cursor_, value32.size());

        switch (event.key)
        {
        case Key::Left:
            if (cursor_ > 0)
            {
                --cursor_;
            }
            return true;
        case Key::Right:
            if (cursor_ < value_.size())
            {
                ++cursor_;
            }
            return true;
        case Key::Home:
            cursor_ = 0;
            return true;
        case Key::End:
            cursor_ = value_.size();
            return true;
        case Key::Backspace:
            if (cursor_ > 0 && !value32.empty())
            {
                value32.erase(value32.begin() + static_cast<std::ptrdiff_t>(cursor_ - 1));
                --cursor_;
                value_ = u32_to_utf8(value32);
            }
            return true;
        case Key::Delete:
            if (cursor_ < value32.size())
            {
                value32.erase(value32.begin() + static_cast<std::ptrdiff_t>(cursor_));
                value_ = u32_to_utf8(value32);
            }
            return true;
        case Key::Character:
            if (!event.ctrl && value32.size() < max_length_ && event.character >= 32)
            {
                value32.insert(value32.begin() + static_cast<std::ptrdiff_t>(cursor_), event.character);
                value_ = u32_to_utf8(value32);
                ++cursor_;
                return true;
            }
            return false;
        default:
            return false;
        }
    }

    Select::Select(std::vector<std::string> options, std::size_t selected)
        : options_(std::move(options)), selected_(selected), active_(selected)
    {
        set_focusable(true);
        if (options_.empty())
        {
            selected_ = 0;
            active_ = 0;
        }
        else
        {
            selected_ = std::min(selected_, options_.size() - 1);
            active_ = selected_;
        }

        style_.foreground = Color::White;
        focus_style_.foreground = Color::Yellow;
        focus_style_.bold = true;
    }

    void Select::set_title(std::string title)
    {
        title_ = std::move(title);
    }

    void Select::set_options(std::vector<std::string> options)
    {
        options_ = std::move(options);
        if (options_.empty())
        {
            selected_ = 0;
            active_ = 0;
            return;
        }
        selected_ = std::min(selected_, options_.size() - 1);
        active_ = std::min(active_, options_.size() - 1);
    }

    const std::vector<std::string> &Select::options() const noexcept
    {
        return options_;
    }

    void Select::set_selected_index(std::size_t index)
    {
        if (options_.empty())
        {
            selected_ = 0;
            active_ = 0;
            return;
        }
        selected_ = std::min(index, options_.size() - 1);
        active_ = selected_;
    }

    std::size_t Select::selected_index() const noexcept
    {
        return selected_;
    }

    const std::string &Select::selected_value() const
    {
        static const std::string empty;
        if (options_.empty())
        {
            return empty;
        }
        return options_[selected_];
    }

    void Select::set_style(Style style)
    {
        style_ = style;
    }

    void Select::set_focus_style(Style style)
    {
        focus_style_ = style;
    }

    void Select::render(Renderer &renderer) const
    {
        if (bounds_.size.width == 0 || bounds_.size.height == 0)
        {
            return;
        }

        const Style active_style = is_focused() ? focus_style_ : style_;
        renderer.draw_text(bounds_.pos, title_, active_style);

        if (options_.empty() || bounds_.size.height < 2)
        {
            renderer.draw_text(Position{bounds_.pos.x, bounds_.pos.y + 1}, "(empty)", active_style);
            return;
        }

        const std::size_t visible = std::min<std::size_t>(options_.size(), bounds_.size.height - 1);
        for (std::size_t i = 0; i < visible; ++i)
        {
            const bool pointed = (i == active_);
            const bool chosen = (i == selected_);
            std::string line = pointed ? "> " : "  ";
            line += chosen ? "(*) " : "( ) ";
            line += options_[i];
            renderer.draw_text(Position{bounds_.pos.x, bounds_.pos.y + static_cast<std::uint32_t>(i + 1)}, line, active_style);
        }
    }

    bool Select::handle_input(const InputEvent &event)
    {
        if (!is_focused() || options_.empty())
        {
            return false;
        }

        switch (event.key)
        {
        case Key::Up:
            if (active_ > 0)
            {
                --active_;
            }
            return true;
        case Key::Down:
            if (active_ + 1 < options_.size())
            {
                ++active_;
            }
            return true;
        case Key::Home:
            active_ = 0;
            return true;
        case Key::End:
            active_ = options_.size() - 1;
            return true;
        case Key::Enter:
            selected_ = active_;
            return true;
        default:
            return false;
        }
    }

    List::List(std::vector<std::string> items)
        : items_(std::move(items))
    {
        set_focusable(true);
        style_.foreground = Color::White;
        focus_style_.foreground = Color::Magenta;
        focus_style_.bold = true;
    }

    void List::set_title(std::string title)
    {
        title_ = std::move(title);
    }

    void List::set_items(std::vector<std::string> items)
    {
        items_ = std::move(items);
        if (items_.empty())
        {
            cursor_ = 0;
            offset_ = 0;
            return;
        }
        cursor_ = std::min(cursor_, items_.size() - 1);
        offset_ = std::min(offset_, cursor_);
    }

    const std::vector<std::string> &List::items() const noexcept
    {
        return items_;
    }

    std::size_t List::cursor_index() const noexcept
    {
        return cursor_;
    }

    const std::string &List::cursor_value() const
    {
        static const std::string empty;
        if (items_.empty())
        {
            return empty;
        }
        return items_[cursor_];
    }

    void List::set_style(Style style)
    {
        style_ = style;
    }

    void List::set_focus_style(Style style)
    {
        focus_style_ = style;
    }

    Button::Button(std::string label, std::function<void()> on_press)
        : label_(std::move(label)), on_press_(std::move(on_press))
    {
        set_focusable(true);
        style_.foreground = Color::White;
        focus_style_.foreground = Color::Green;
        focus_style_.bold = true;
    }

    void Button::set_label(std::string label)
    {
        label_ = std::move(label);
    }

    const std::string &Button::label() const noexcept
    {
        return label_;
    }

    void Button::set_on_press(std::function<void()> on_press)
    {
        on_press_ = std::move(on_press);
    }

    void Button::set_style(Style style)
    {
        style_ = style;
    }

    void Button::set_focus_style(Style style)
    {
        focus_style_ = style;
    }

    void Button::render(Renderer &renderer) const
    {
        if (bounds_.size.width == 0 || bounds_.size.height == 0)
        {
            return;
        }

        const Style active_style = is_focused() ? focus_style_ : style_;
        std::string line = is_focused() ? "[ " : "  ";
        line += label_;
        line += is_focused() ? " ]" : "  ";
        renderer.draw_text(bounds_.pos, line, active_style);
    }

    bool Button::handle_input(const InputEvent &event)
    {
        if (!is_focused())
        {
            if (event.kind == EventKind::Mouse && event.action == MouseAction::Press && bounds_.contains(event.position))
            {
                if (on_press_)
                {
                    on_press_();
                }
                return true;
            }
            return false;
        }

        if (event.kind == EventKind::Mouse && event.action == MouseAction::Press && bounds_.contains(event.position))
        {
            if (on_press_)
            {
                on_press_();
            }
            return true;
        }

        if (event.key == Key::Enter || (event.key == Key::Character && event.character == U' '))
        {
            if (on_press_)
            {
                on_press_();
            }
            return true;
        }

        return false;
    }

    void List::render(Renderer &renderer) const
    {
        if (bounds_.size.width == 0 || bounds_.size.height == 0)
        {
            return;
        }

        const Style active_style = is_focused() ? focus_style_ : style_;
        renderer.draw_text(bounds_.pos, title_, active_style);

        if (items_.empty() || bounds_.size.height < 2)
        {
            renderer.draw_text(Position{bounds_.pos.x, bounds_.pos.y + 1}, "(empty)", active_style);
            return;
        }

        const std::size_t visible_rows = std::min<std::size_t>(items_.size(), bounds_.size.height - 1);
        const std::size_t start = std::min(offset_, items_.size() - 1);
        const std::size_t end = std::min(items_.size(), start + visible_rows);
        std::size_t row = 0;

        for (std::size_t i = start; i < end; ++i)
        {
            std::string line = (i == cursor_) ? "> " : "  ";
            line += items_[i];
            renderer.draw_text(Position{bounds_.pos.x, bounds_.pos.y + static_cast<std::uint32_t>(row + 1)}, line, active_style);
            ++row;
        }
    }

    bool List::handle_input(const InputEvent &event)
    {
        if (!is_focused() || items_.empty())
        {
            return false;
        }

        const std::size_t max_index = items_.size() - 1;
        const std::size_t visible = bounds_.size.height > 1 ? static_cast<std::size_t>(bounds_.size.height - 1) : 1;

        switch (event.key)
        {
        case Key::Up:
            if (cursor_ > 0)
            {
                --cursor_;
            }
            break;
        case Key::Down:
            if (cursor_ < max_index)
            {
                ++cursor_;
            }
            break;
        case Key::Home:
            cursor_ = 0;
            break;
        case Key::End:
            cursor_ = max_index;
            break;
        case Key::PageUp:
            cursor_ = (cursor_ > visible) ? (cursor_ - visible) : 0;
            break;
        case Key::PageDown:
            cursor_ = std::min(max_index, cursor_ + visible);
            break;
        default:
            return false;
        }

        if (cursor_ < offset_)
        {
            offset_ = cursor_;
        }
        else if (cursor_ >= offset_ + visible)
        {
            offset_ = cursor_ - visible + 1;
        }

        return true;
    }

} // namespace coramux
