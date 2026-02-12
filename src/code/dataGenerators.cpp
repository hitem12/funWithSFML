#include "dataGenerators.hpp"

#include <iostream>
void helper::updateLayerClickArea(const Layer& layer, const sf::Window& window,
                                  sf::IntRect& clickArea) {
    sf::Vector2u winSize = window.getSize();
    sf::FloatRect view = layer.view.getViewport();
    clickArea.position.x = view.position.x * winSize.x;
    clickArea.position.y = view.position.y * winSize.y;
    clickArea.size.x = view.size.x * winSize.x;
    clickArea.size.y = view.size.y * winSize.y;
    std::cout << "click area: " << clickArea.position << ", " << clickArea.size << std::endl;
}