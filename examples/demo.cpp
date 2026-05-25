#include <coramux/app.hpp>
#include <coramux/component.hpp>
#include <coramux/terminal.hpp>

#include <iostream>
#include <memory>
#include <utility>
#include <vector>

int main()
{
    using namespace coramux;

    auto root = std::make_unique<Stack>(Axis::Vertical, Padding{1}, 1);

    Style title_style;
    title_style.foreground = Color::Cyan;
    title_style.bold = true;
    root->add(std::make_unique<Text>("coramux interactive demo", title_style));

    Style info_style;
    info_style.foreground = Color::White;
    root->add(std::make_unique<Text>("Tab/Shift+Tab: focus  Arrow keys: navigate  Esc: quit", info_style));

    auto input = std::make_unique<TextInput>("Project", "coramux");
    input->set_placeholder("enter project name");
    root->add(std::move(input));

    auto select = std::make_unique<Select>(std::vector<std::string>{"Light", "Dark", "System"}, 0);
    select->set_title("Theme");
    root->add(std::move(select));

    auto list = std::make_unique<List>(
        std::vector<std::string>{"Build core renderer", "Add widgets", "Improve input decoding", "Write docs", "Ship v1.1"});
    list->set_title("Roadmap");
    root->add(std::move(list));

    App app(std::move(root));
    Terminal terminal(std::cout);
    return app.run(terminal);
}
