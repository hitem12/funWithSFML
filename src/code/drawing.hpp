#pragma once
#include <SFML/Graphics.hpp>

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
        target.draw(background, states);
        for (const auto& d : _objects.position) {
            sf::CircleShape circle(5.f);
            circle.setPosition(d);
            circle.setFillColor(sf::Color::White);
            target.draw(circle, states);
        }
    }
    const Objects& _objects;
};
