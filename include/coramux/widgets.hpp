#ifndef CORAMUX_WIDGETS_HPP
#define CORAMUX_WIDGETS_HPP

#include <memory>
#include <string>
#include <vector>

#include <coramux/event.hpp>
#include <coramux/layout.hpp>
#include <coramux/surface.hpp>

namespace coramux
{

    class Widget
    {
    public:
        virtual ~Widget() = default;

        [[nodiscard]] const Rect &frame() const noexcept;
        virtual void setFrame(const Rect &frame) noexcept;
        virtual void layout(const Rect &frame);
        virtual void render(Surface &surface) const = 0;
        virtual bool handleEvent(const Event &event);

    protected:
        Rect frame_{};
    };

    class Label : public Widget
    {
    public:
        Label() = default;
        explicit Label(std::string text);

        void setText(std::string text);
        void setForeground(Color color);
        void setBackground(Color color);

        void render(Surface &surface) const override;

    private:
        std::string text_{};
        Color foreground_{};
        Color background_{};
    };

    class Box : public Widget
    {
    public:
        Box() = default;
        explicit Box(std::unique_ptr<Widget> child);

        void setChild(std::unique_ptr<Widget> child);
        Widget *child() noexcept;
        const Widget *child() const noexcept;

        void setPadding(Padding padding) noexcept;
        void setBorderColor(Color color);

        void layout(const Rect &frame) override;
        void render(Surface &surface) const override;
        bool handleEvent(const Event &event) override;

    private:
        std::unique_ptr<Widget> child_{};
        Padding padding_{};
        Color borderColor_{};
    };

    class Stack : public Widget
    {
    public:
        explicit Stack(LayoutDirection direction = LayoutDirection::Vertical);

        void setDirection(LayoutDirection direction) noexcept;
        void setGap(int gap) noexcept;
        void setAlign(LayoutAlign align) noexcept;

        void add(std::unique_ptr<Widget> child);
        std::vector<std::unique_ptr<Widget>> &children() noexcept;
        const std::vector<std::unique_ptr<Widget>> &children() const noexcept;

        void layout(const Rect &frame) override;
        void render(Surface &surface) const override;
        bool handleEvent(const Event &event) override;

    private:
        LayoutDirection direction_ = LayoutDirection::Vertical;
        LayoutAlign align_ = LayoutAlign::Stretch;
        int gap_ = 0;
        std::vector<std::unique_ptr<Widget>> children_{};
    };

} // namespace coramux

#endif // CORAMUX_WIDGETS_HPP
