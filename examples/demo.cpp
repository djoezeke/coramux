#include <coramux/coramux.hpp>

#include <iostream>
#include <memory>

int main()
{
    using namespace coramux;

    Surface surface{80, 20};
    surface.clear();

    Stack root{LayoutDirection::Vertical};
    root.setGap(1);

    auto title = std::make_unique<Label>("coramux");
    auto subtitle = std::make_unique<Label>("A lightweight terminal UI toolkit for C++");
    auto box = std::make_unique<Box>(std::make_unique<Label>("Customizable layouts, widgets, and terminal-aware rendering."));
    box->setPadding(Padding{1, 1, 1, 1});
    box->setBorderColor(RGB(100, 180, 255));

    root.add(std::move(title));
    root.add(std::move(subtitle));
    root.add(std::move(box));

    root.layout(Rect{0, 0, surface.width(), surface.height()});
    root.render(surface);

    std::cout << surface.render() << reset;
    return 0;
}
