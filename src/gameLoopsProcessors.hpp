#pragma once
#include <imgui.h>

#include <SFML/Graphics.hpp>

#include "data/Layers.hpp"

namespace vfun {
enum class InputFlag {
    None,
    ChangeSetings,
};
struct SFEventLoopVariables {
    float velocityStep = 1.f;
    InputFlag inputFlag = InputFlag::None;
    std::chrono::steady_clock::time_point lastFrameTime = std::chrono::steady_clock::now();
    bool testbool = false;
};

class GameLoopsProcessor {
   public:
    static void ProcessSFEvents(const sf::Event& event, sf::RenderWindow& window, Layers& layers,
                                SFEventLoopVariables& variables, const ImGuiIO& io);
};
};