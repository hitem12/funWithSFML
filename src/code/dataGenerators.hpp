#pragma once
#include <SFML/Graphics.hpp>

#include "data/Layers.hpp"

class helper {
   public:
    static void updateLayerClickArea(const Layer& layer, const sf::Window& window,
                                     sf::IntRect& clickArea);
};