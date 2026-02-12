#include <imgui-SFML.h>
#include <imgui.h>

#include <CLI/CLI.hpp>
#include <algorithm>
#include <chrono>
#include <map>
#include <print>
#include <ranges>

#include "code/dataGenerators.hpp"
#include "code/drawing.hpp"
#include "code/objectGenerator.hpp"
#include "data/Layers.hpp"
#include "gameLoopsProcessors.hpp"
using namespace std::literals;

int main(const int argc, const char* const argv[]) {
    CLI::App app{"Graphic fun"};
    bool optionalWindowsFlag = false;
    app.add_option("-o, --optional-window", optionalWindowsFlag,
                   "Create an additional window for each layer")
        ->default_val(false);
    CLI11_PARSE(app, argc, argv);
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My window");
    window.setFramerateLimit(60);
    window.setPosition(sf::Vector2i(100, 100));
    if (ImGui::SFML::Init(window, true)) {
        std::println("ImGui-SFML initialized successfully");
    } else {
        std::println(stderr, "Failed to initialize ImGui-SFML");
        return -1;
    }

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
        if (optionalWindowsFlag) {
            optionalWindows.emplace(l.zIndex, sf::RenderWindow{sf::VideoMode({800, 600}),
                                                               std::format("Layer: {}", l.zIndex)});
        }
    }

    std::ranges::for_each(optionalWindows, [](std::pair<const int, sf::RenderWindow>& x) {
        x.second.setFramerateLimit(60);
        x.second.setPosition(sf::Vector2i(100 + 800 * x.first + 50, 100 + 600 + 50));
    });

    float velocityStep = 1.f;
    InputFlag inputFlag = InputFlag::None;
    // run the program as long as the window is open
    auto lastFrameTime = std::chrono::steady_clock::now();
    SFEventLoopVariables loopVariables;
    while (window.isOpen()) {
        const auto timePoint = std::chrono::steady_clock::now();
        const auto deltaTime = timePoint - lastFrameTime;
        lastFrameTime = timePoint;

        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            ImGuiIO& io = ImGui::GetIO();
            GameLoopsProcessor::ProcessSFEvents(*event, window, layers, loopVariables, io);
        }
        if (optionalWindowsFlag) {
            for (auto& win : optionalWindows) {
                while (const std::optional event = win.second.pollEvent()) {
                    if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                        ObjectGenerator::addObject(layers.layers.find(win.first)->objects,
                                                   static_cast<sf::Vector2f>(mouseEvent->position),
                                                   7.f);
                    }
                }
            }
        }

        ImGui::SFML::Update(window, sf::microseconds(deltaTime.count()));

        ImGui::ShowDemoWindow();

        window.clear(sf::Color::Black);
        for (auto& l : layers.layers) {
            window.setView(l.view);
            window.draw(Drawler(l.objects));
        }
        ImGui::SFML::Render(window);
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
