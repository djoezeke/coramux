#include <coramux/widgets.hpp>

#include <algorithm>
#include <utility>

#ifdef CORAMUX_IMPLEMENTATION

namespace coramux
{
    const Rect &Widget::frame() const noexcept { return frame_; }

    void Widget::setFrame(const Rect &frame) noexcept
    {
        frame_ = frame;
    }

    void Widget::layout(const Rect &frame)
    {
        frame_ = frame;
    }

    bool Widget::handleEvent(const Event &)
    {
        return false;
    }

    Label::Label(std::string text) : text_(std::move(text)) {}

    void Label::setText(std::string text)
    {
        text_ = std::move(text);
    }

    void Label::setForeground(Color color)
    {
        foreground_ = color;
    }

    void Label::setBackground(Color color)
    {
        background_ = color;
    }

    void Label::render(Surface &surface) const
    {
        surface.drawText(frame_.x, frame_.y, text_, foreground_, background_);
    }

    Box::Box(std::unique_ptr<Widget> child) : child_(std::move(child)) {}

    void Box::setChild(std::unique_ptr<Widget> child)
    {
        child_ = std::move(child);
    }

    Widget *Box::child() noexcept
    {
        return child_.get();
    }

    const Widget *Box::child() const noexcept
    {
        return child_.get();
    }

    void Box::setPadding(Padding padding) noexcept
    {
        padding_ = padding;
    }

    void Box::setBorderColor(Color color)
    {
        borderColor_ = color;
    }

    void Box::layout(const Rect &frame)
    {
        frame_ = frame;
        if (child_)
        {
            child_->layout(inset(frame_, padding_));
        }
    }

    void Box::render(Surface &surface) const
    {
        Surface::Cell borderCell{};
        borderCell.foreground = borderColor_;
        surface.drawBorder(frame_, borderCell);

        if (child_)
        {
            child_->render(surface);
        }
    }

    bool Box::handleEvent(const Event &event)
    {
        return child_ ? child_->handleEvent(event) : false;
    }

    Stack::Stack(LayoutDirection direction) : direction_(direction) {}

    void Stack::setDirection(LayoutDirection direction) noexcept
    {
        direction_ = direction;
    }

    void Stack::setGap(int gap) noexcept
    {
        gap_ = std::max(0, gap);
    }

    void Stack::setAlign(LayoutAlign align) noexcept
    {
        align_ = align;
    }

    void Stack::add(std::unique_ptr<Widget> child)
    {
        children_.push_back(std::move(child));
    }

    std::vector<std::unique_ptr<Widget>> &Stack::children() noexcept
    {
        return children_;
    }

    const std::vector<std::unique_ptr<Widget>> &Stack::children() const noexcept
    {
        return children_;
    }

    void Stack::layout(const Rect &frame)
    {
        frame_ = frame;

        const auto frames = split(frame_, children_.size(), direction_, gap_, align_);
        for (std::size_t i = 0; i < children_.size(); ++i)
        {
            if (children_[i])
            {
                children_[i]->layout(frames[i]);
            }
        }
    }

    void Stack::render(Surface &surface) const
    {
        for (const auto &child : children_)
        {
            if (child)
            {
                child->render(surface);
            }
        }
    }

    bool Stack::handleEvent(const Event &event)
    {
        for (const auto &child : children_)
        {
            if (child && child->handleEvent(event))
            {
                return true;
            }
        }

        return false;
    }

} // namespace coramux

#endif // CORAMUX_IMPLEMENTATION
