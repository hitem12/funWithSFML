#pragma once
#include <SFML/Graphics.hpp>

namespace vfun {
class Drawler : public sf::Drawable {
   public:
    Drawler(const Objects& objs) : _objects(objs) {}
    Drawler() = delete;
    Drawler(const Drawler&) = delete;
    Drawler& operator=(const Drawler&) = delete;

   private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const {
        sf::RectangleShape background({800.f, 600.f});
        background.setFillColor(_objects.color);
        background.setPosition({0.f, 0.f});
        target.draw(background, states);
        for (const auto& [d, size] : std::views::zip(_objects.position, _objects.size)) {
            sf::CircleShape circle(size);
            circle.setOrigin({size, size});
            circle.setPosition(d);
            circle.setFillColor(sf::Color::White);
            target.draw(circle, states);
        }
    }
    const Objects& _objects;
};
};