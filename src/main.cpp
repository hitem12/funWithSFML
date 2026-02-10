#include <algorithm>
#include <map>
#include <print>
#include <ranges>

#include "code/dataGenerators.hpp"
#include "code/drawing.hpp"
#include "code/objectGenerator.hpp"
#include "data/Layers.hpp"

enum class InputFlag {
    None,
    ChangeSetings,
};
int main(const int argc, const char* const argv[]) {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My window");
    window.setFramerateLimit(60);
    window.setPosition(sf::Vector2i(100, 100));

    std::map<int, sf::RenderWindow> optionalWindows;

    Layers layers{{
        {Layer{0,
               sf::View{sf::Rect<float>({0, 0}, {800, 600})},
               {},
               Objects{.color = sf::Color::Cyan}}},
        {Layer{1,
               sf::View{sf::Rect<float>({0, 0}, {800, 600})},
               {},
               Objects{.color = sf::Color::Magenta}}},
        {Layer{2,
               sf::View{sf::Rect<float>({0, 0}, {800, 600})},
               {},
               Objects{.color = sf::Color::Green}}},
    }};

    layers.layers.find(0)->view.setViewport(sf::FloatRect({0.f, 0.f}, {0.5f, 1.f}));
    layers.layers.find(1)->view.setViewport(sf::FloatRect({0.5f, 0.f}, {0.5f, 1.f}));
    layers.layers.find(2)->view.setViewport(sf::FloatRect({0.25f, 0.25f}, {0.5f, 0.5f}));

    for (auto& l : layers.layers) {
        helper::updateLayerClickArea(l, window, l.clickArea);
        l.view.setSize({400, 600});
        optionalWindows.emplace(l.zIndex, sf::RenderWindow{sf::VideoMode({800, 600}),
                                                           std::format("Layer: {}", l.zIndex)});
    }
    std::ranges::for_each(optionalWindows, [](std::pair<const int, sf::RenderWindow>& x) {
        x.second.setFramerateLimit(60);
        x.second.setPosition(sf::Vector2i(100 + 800 * x.first + 50, 100 + 600 + 50));
    });

    float velocityStep = 1.f;
    InputFlag inputFlag = InputFlag::None;
    // run the program as long as the window is open
    while (window.isOpen()) {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent()) {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                // Handle mouse button press at (mouseEvent.position.x, mouseEvent.position.y)
                for (auto& l : layers.layers | std::views::reverse) {
                    if (l.clickArea.contains(mouseEvent->position)) {
                        sf::Vector2f coords = window.mapPixelToCoords(mouseEvent->position, l.view);
                        ObjectGenerator::addObject(l.objects, coords, 30.f);
                        break;
                    };
                }
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                switch (key->scancode) {
                    case sf::Keyboard::Scancode::Up:
                        std::ranges::for_each(layers.layers, [&velocityStep](const Layer& l) {
                            ObjectGenerator::raiseVelocity(l.objects, {0.f, -velocityStep});
                        });
                        break;
                    case sf::Keyboard::Scancode::Down:
                        std::ranges::for_each(layers.layers, [&velocityStep](const Layer& l) {
                            ObjectGenerator::raiseVelocity(l.objects, {0.f, velocityStep});
                        });
                        break;
                    case sf::Keyboard::Scancode::Left:
                        std::ranges::for_each(layers.layers, [&velocityStep](const Layer& l) {
                            ObjectGenerator::raiseVelocity(l.objects, {-velocityStep, 0.0f});
                        });
                        break;
                    case sf::Keyboard::Scancode::Right:
                        std::ranges::for_each(layers.layers, [&velocityStep](const Layer& l) {
                            ObjectGenerator::raiseVelocity(l.objects, {velocityStep, 0.f});
                        });
                        break;
                    case sf::Keyboard::Scancode::Space:
                        if (inputFlag == InputFlag::ChangeSetings) {
                            break;
                        }
                        velocityStep += 0.5f;
                        std::println("velocity step: {}", velocityStep);
                        inputFlag = InputFlag::ChangeSetings;
                        break;
                    case sf::Keyboard::Scancode::LAlt:
                        if (inputFlag == InputFlag::ChangeSetings) {
                            break;
                        }
                        velocityStep -= 0.5f;
                        velocityStep = std::max(0.5f, velocityStep);
                        std::println("velocity step: {}", velocityStep);
                        break;
                    case sf::Keyboard::Scancode::S:
                        if (inputFlag == InputFlag::ChangeSetings) {
                            break;
                        }
                        std::ranges::for_each(layers.layers, [](const Layer& l) {
                            ObjectGenerator::stopAll(l.objects);
                        });
                        inputFlag = InputFlag::ChangeSetings;
                        break;
                    default:;
                };

            } else if (const auto* key = event->getIf<sf::Event::KeyReleased>()) {
                std::ranges::for_each(layers.layers, [key, &inputFlag](const Layer& l) {
                    switch (key->scancode) {
                        case sf::Keyboard::Scancode::Space:
                        case sf::Keyboard::Scancode::LAlt:
                        case sf::Keyboard::Scancode::S:
                            inputFlag = InputFlag::None;
                            break;
                        default:;
                    }
                });
            }
        }

        for (auto& win : optionalWindows) {
            while (const std::optional event = win.second.pollEvent()) {
                if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                    ObjectGenerator::addObject(layers.layers.find(win.first)->objects,
                                               static_cast<sf::Vector2f>(mouseEvent->position),
                                               7.f);
                }
            }
        }

        window.clear(sf::Color::Black);
        for (auto& l : layers.layers) {
            window.setView(l.view);
            window.draw(Drawler(l.objects));
        }
        window.display();
        for (auto& win : optionalWindows) {
            win.second.clear();
            win.second.draw(Drawler(layers.layers.find(win.first)->objects));
            win.second.display();
        }
        std::ranges::for_each(layers.layers, [](const Layer& l) {
            ObjectGenerator::updateState(l.objects);
            ObjectGenerator::resolveColision(l.objects);
        });
    }
}
