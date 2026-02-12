#include "gameLoopsProcessors.hpp"

#include <algorithm>
#include <ranges>

#include "code/dataGenerators.hpp"
#include "code/objectGenerator.hpp"
void GameLoopsProcessor::ProcessSFEvents(const sf::Event& event, sf::RenderWindow& window,
                                         Layers& layers, SFEventLoopVariables& variables,
                                         const ImGuiIO& io) {
    if (event.is<sf::Event::Closed>()) {
        window.close();
    } else if (const auto newSize = event.getIf<sf::Event::Resized>()) {
        for (auto& l : layers.layers) {
            helper::updateLayerClickArea(l, window, l.clickArea);
        }
    } else if (const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (io.WantCaptureMouse) {
            std::println("key capture by imgui");
            return;
        }
        std::println("cicked at: {}, {}", mouseEvent->position.x, mouseEvent->position.y);
        for (auto& l : layers.layers | std::views::reverse) {
            if (l.clickArea.contains(mouseEvent->position)) {
                sf::Vector2f coords = window.mapPixelToCoords(mouseEvent->position, l.view);
                ObjectGenerator::addObject(l.objects, coords, 3.f);
                break;
            };
        }

    } else if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (io.WantCaptureKeyboard) {
            return;
        }
        switch (key->scancode) {
            case sf::Keyboard::Scancode::Up:
                std::ranges::for_each(layers.layers, [&variables](const Layer& l) {
                    ObjectGenerator::raiseVelocity(l.objects, {0.f, -variables.velocityStep});
                });
                break;
            case sf::Keyboard::Scancode::Down:
                std::ranges::for_each(layers.layers, [&variables](const Layer& l) {
                    ObjectGenerator::raiseVelocity(l.objects, {0.f, variables.velocityStep});
                });
                break;
            case sf::Keyboard::Scancode::Left:
                std::ranges::for_each(layers.layers, [&variables](const Layer& l) {
                    ObjectGenerator::raiseVelocity(l.objects, {-variables.velocityStep, 0.0f});
                });
                break;
            case sf::Keyboard::Scancode::Right:
                std::ranges::for_each(layers.layers, [&variables](const Layer& l) {
                    ObjectGenerator::raiseVelocity(l.objects, {variables.velocityStep, 0.f});
                });
                break;
            case sf::Keyboard::Scancode::Space:
                if (variables.inputFlag == InputFlag::ChangeSetings) {
                    break;
                }
                variables.velocityStep += 0.5f;
                variables.velocityStep = variables.velocityStep;
                std::println("velocity step: {}", variables.velocityStep);
                variables.inputFlag = InputFlag::ChangeSetings;
                break;
            case sf::Keyboard::Scancode::LAlt:
                if (variables.inputFlag == InputFlag::ChangeSetings) {
                    break;
                }
                variables.velocityStep -= 0.5f;
                variables.velocityStep = std::max(0.5f, variables.velocityStep);
                std::println("velocity step: {}", variables.velocityStep);
                break;
            case sf::Keyboard::Scancode::S:
                if (variables.inputFlag == InputFlag::ChangeSetings) {
                    break;
                }
                std::ranges::for_each(layers.layers,
                                      [](const Layer& l) { ObjectGenerator::stopAll(l.objects); });
                variables.inputFlag = InputFlag::ChangeSetings;
                break;
            default:;
        };

    } else if (const auto* key = event.getIf<sf::Event::KeyReleased>()) {
        std::ranges::for_each(layers.layers, [key, &variables](const Layer& l) {
            switch (key->scancode) {
                case sf::Keyboard::Scancode::Space:
                case sf::Keyboard::Scancode::LAlt:
                case sf::Keyboard::Scancode::S:
                    variables.inputFlag = InputFlag::None;
                    break;
                default:;
            }
        });
    }
}
