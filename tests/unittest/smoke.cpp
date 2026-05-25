#include <coramux/coramux.hpp>

#include <cassert>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    using namespace coramux;

    assert(display_width("你好") == 4);
    assert(ansi_sequence({Color::rgb(12, 34, 56)}).find("38;2;12;34;56") != std::string::npos);

    Renderer renderer({40, 10});

    bool button_pressed = false;
    auto root = std::make_unique<Stack>(Axis::Vertical, Padding{1}, 1);
    auto input = std::make_unique<TextInput>("Name", "coramux");
    auto select = std::make_unique<Select>(std::vector<std::string>{"Light", "Dark"}, 0);
    auto list = std::make_unique<List>(std::vector<std::string>{"Build", "Render", "Input"});
    auto button = std::make_unique<Button>("Launch", [&]() { button_pressed = true; });

    input->set_focusable(true);
    select->set_focusable(true);
    list->set_focusable(true);

    root->add(std::make_unique<Text>("coramux", Style{}));
    root->add(std::move(input));
    root->add(std::move(select));
    root->add(std::move(list));
    root->add(std::move(button));

    root->layout(Rect{Position{0, 0}, renderer.size()});
    root->render(renderer);

    const std::string frame = renderer.render_to_string(false);
    assert(!frame.empty());
    assert(frame.find("coramux") != std::string::npos);
    assert(frame.find("Name") != std::string::npos);

    std::stringstream input_stream;
    input_stream.put('\t');

    Terminal terminal;
    const InputEvent event = terminal.read_event(input_stream);
    assert(event.kind == EventKind::Key);
    assert(event.key == Key::Tab);

    InputEvent tab{};
    tab.kind = EventKind::Key;
    tab.key = Key::Tab;
    root->handle_input(tab);
    root->handle_input(tab);
    root->handle_input(tab);
    root->handle_input(tab);

    InputEvent enter{};
    enter.kind = EventKind::Key;
    enter.key = Key::Enter;
    enter.character = U'\n';
    root->handle_input(enter);
    assert(button_pressed);

    return 0;
}
