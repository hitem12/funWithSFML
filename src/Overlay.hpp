#pragma once
#include <imgui-SFML.h>
#include <imgui.h>

class Overlay {
   public:
    Overlay() = default;
    Overlay(const Overlay&) = delete;
    Overlay& operator=(const Overlay&) = delete;
    ~Overlay() = default;
};