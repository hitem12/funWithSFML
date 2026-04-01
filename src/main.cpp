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
#include "joltHello.hpp"
using namespace std::literals;
using namespace vfun;
int main(const int argc, const char* const argv[]) {
    CLI::App app{"Graphic fun"};
    bool optionalWindowsFlag = false;
    app.add_option("-o, --optional-window", optionalWindowsFlag,
                   "Create an additional window for each layer")
        ->default_val(false);
    CLI11_PARSE(app, argc, argv);
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My window");
    window.setVerticalSyncEnabled(true);
    window.setPosition(sf::Vector2i(100, 100));
    if (!ImGui::SFML::Init(window, true)) {
        std::println(stderr, "Failed to initialize ImGui-SFML");
        return -1;
    }

    std::map<int, sf::RenderWindow> optionalWindows;

    vfun::Layers layers{{
        {Layer{0,
               sf::View{sf::Rect<float>({0, 0}, {800, 600})},
               {},
               Objects{.color = sf::Color::Cyan}}},
        // {Layer{1,
        //        sf::View{sf::Rect<float>({0, 0}, {800, 600})},
        //        {},
        //        Objects{.color = sf::Color::Magenta}}},
        // {Layer{2,
        //        sf::View{sf::Rect<float>({0, 0}, {800, 600})},
        //        {},
        //        Objects{.color = sf::Color::Green}}},
    }};

    layers.layers.find(0)->view.setViewport(sf::FloatRect({0.f, 0.f}, {0.5f, 1.f}));
    // layers.layers.find(1)->view.setViewport(sf::FloatRect({0.5f, 0.f}, {0.5f, 1.f}));
    // layers.layers.find(2)->view.setViewport(sf::FloatRect({0.25f, 0.25f}, {0.5f, 0.5f}));
    for (auto& l : layers.layers) {
        helper::updateLayerClickArea(l, window, l.clickArea);
        if (l.zIndex == 2) {
            l.view.setSize({400, 300});
        } else {
            l.view.setSize({400, 600});
        }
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
    JoltHello joltHello;
    joltHello.JoltEntryPoint();
    while (window.isOpen()) {
        const auto timePoint = std::chrono::steady_clock::now();
        auto deltaTime = timePoint - lastFrameTime;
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

        ImGui::SFML::Update(
            window, sf::Time(std::chrono::duration_cast<std::chrono::microseconds>(deltaTime)));

        ImGui::ShowDemoWindow();
        ImGui::SetNextWindowSize({200, 100}, ImGuiCond_FirstUseEver);
        if (ImGui::Begin("Trace", nullptr, ImGuiWindowFlags_MenuBar)) {
            if (ImGui::BeginMenuBar()) {
                if (ImGui::BeginMenu("Options")) {
                    ImGui::MenuItem("Stop", nullptr, &loopVariables.testbool);
                    ImGui::EndMenu();
                }
                ImGui::EndMenuBar();
            }
            ImGui::End();
        }
        if (ImGui::Begin("Debug", nullptr)) {
            static int selectedLayerId = 0;
            // right
            {
                for (const Layer& l : std::views::all(layers.layers)) {
                    ImGui::BeginChild("left pane", ImVec2(150, 0),
                                      ImGuiChildFlags_Borders | ImGuiChildFlags_ResizeX);
                    char label[128];
                    sprintf(label, "Layer %d", l.zIndex);
                    if (ImGui::Selectable(label, selectedLayerId == l.zIndex,
                                          ImGuiSelectableFlags_::ImGuiSelectableFlags_None)) {
                        selectedLayerId = l.zIndex;
                    }
                    ImGui::EndChild();
                }
            }
            ImGui::SameLine();
            /*  Middle */
            static size_t selectedObject = 0;
            auto selectedLayer = layers.layers.find(selectedLayerId);
            {
                if (selectedLayer != layers.layers.end()) {
                    char label[128];
                    for (size_t i = 0; i < selectedLayer->objects.position.size(); ++i) {
                        ImGui::BeginChild("Middle", ImVec2(150, 0),
                                          ImGuiChildFlags_Borders | ImGuiChildFlags_ResizeX);
                        if (ImGui::Selectable(std::format("Object {}", i).c_str(),
                                              selectedObject == i,
                                              ImGuiSelectableFlags_::ImGuiSelectableFlags_None)) {
                            selectedObject = i;
                        }
                        ImGui::EndChild();
                    }
                }
            }
            ImGui::SameLine();
            /* Right */
            {
                if (selectedLayer->objects.position.size() > selectedObject &&
                    selectedLayer->objects.velocity.size() > selectedObject &&
                    selectedLayer->objects.size.size() > selectedObject) {
                    ImGui::BeginChild("Right", ImVec2(0, 0), ImGuiChildFlags_Borders);
                    ImGui::InputFloat2(std::format("Position").c_str(),
                                       &selectedLayer->objects.position[selectedObject].x);
                    ImGui::InputFloat2(std::format("Velocity").c_str(),
                                       &selectedLayer->objects.velocity[selectedObject].x);
                    ImGui::InputFloat(std::format("Size").c_str(),
                                      &selectedLayer->objects.size[selectedObject], 0.1f, 1.f);
                    ImGui::EndChild();
                }
            }

            ImGui::End();
        }
        ImGuiWindowFlags window_flags =
            ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
            ImGuiWindowFlags_NoNav;
        ImGui::SetNextWindowBgAlpha(0.35f);  // Transparent background
        if (ImGui::Begin("Overlay", nullptr, window_flags)) {
            float fps = deltaTime.count() > 0
                            ? 1.f / (std::chrono::duration<double>(deltaTime).count())
                            : 0.f;
            ImGui::Text("FPS sfml: %.1f", fps);
            ImGui::Text("FPS imgui: %.1f", ImGui::GetIO().Framerate);
            ImGui::Text(std::format("velocity step: {}", loopVariables.velocityStep).c_str());
            ImGui::Text(std::format("testbool: {}", loopVariables.testbool).c_str());
        }
        ImGui::End();
        // if (ImGui) std::println("testbool: {}", loopVariables.testbool);
        window.clear(sf::Color::Black);
        for (auto& l : layers.layers) {
            // window.setView(l.view);
            auto spherePosition = joltHello.GetSpherePosition();
            auto floorPosition = joltHello.GetFloorPosition();
            sf::RectangleShape floorShape;
            floorShape.setSize({500.f, 5.f});
            floorShape.setPosition({400 + floorPosition.GetX(), 10 + 300 + floorPosition.GetY()});
            floorShape.setFillColor(sf::Color::Red);
            window.draw(floorShape);
            sf::CircleShape sphereShape(20.f);
            sphereShape.setPosition({400 + spherePosition.GetX(), 300 + spherePosition.GetY()});
            sphereShape.setFillColor(sf::Color::White);
            window.draw(sphereShape);
            // window.draw(Drawler(l.objects));
        }
        ImGui::SFML::Render(window);
        window.display();
        for (auto& win : optionalWindows) {
            win.second.clear();
            win.second.draw(Drawler(layers.layers.find(win.first)->objects));
            win.second.display();
        }
        joltHello.JoltUpdateLoop(deltaTime);
        // std::ranges::for_each(layers.layers,
        //                       [](const Layer& l) { ObjectGenerator::updateState(l.objects); });
    }
    joltHello.JoltExitPoint();
    ImGui::SFML::Shutdown();
}