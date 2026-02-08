#pragma once
#include <SFML/Graphics/CircleShape.hpp>
#include <algorithm>
#include <cmath>
#include <ranges>

#include "data/Layers.hpp"

class ObjectGenerator {
   public:
    static void addObject(Objects& obj, const sf::Vector2f& position, float size) {
        obj.position.emplace_back(position);
        obj.size.emplace_back(size);
        obj.velocity.emplace_back(sf::Vector2f{});
    }
    static void raiseVelocity(Objects& obj, const sf::Vector2f d_velocity) {
        for (auto& v : obj.velocity) {
            v += d_velocity;
        }
    }
    static void updateState(Objects& obj) {
        std::vector<sf::Vector2f> newPositionState;
        std::vector<sf::Vector2f> newVelocityState;
        newPositionState.reserve(obj.position.size());
        newVelocityState.reserve(obj.velocity.size());
        constexpr sf::FloatRect gameField({0.f, 0.f}, {800.f, 600.f});
        for (auto const& [p, v] : std::views::zip(obj.position, obj.velocity)) {
            auto newPosition = p + v;
            if (gameField.contains(newPosition)) {
                newPositionState.emplace_back(newPosition);
                newVelocityState.emplace_back(v);
            } else {
                newPositionState.emplace_back(p);
                newVelocityState.emplace_back(-v);
            }
        }
        obj.position = newPositionState;
        obj.velocity = newVelocityState;
    }
    static void resolveColision(Objects& obj) {
        std::vector<sf::Vector2f> newVelocityState = obj.velocity;
        for (size_t i = 0; i < obj.position.size(); ++i) {
            for (size_t j = i + 1; j < obj.position.size(); ++j) {
                auto circle_2 = sf::CircleShape(obj.size[j]);
                auto circle = sf::CircleShape(obj.size[i]);
                circle.setPosition(obj.position[i]);
                circle_2.setPosition(obj.position[j]);
                if (circle.getGlobalBounds().findIntersection(circle_2.getGlobalBounds())) {
                    // auto normal = obj.position[i] - obj.position[j];
                    // ObjectGenerator::reflect(obj.velocity[i], normal / normal.length());

                    // auto vRel =
                    //     std::ranges::fold_left(std::vector{obj.velocity[i], obj.velocity[j]},
                    //                            sf::Vector2f(), std::minus<sf::Vector2f>());
                    // std::atan2(obj.velocity[i].y, obj.velocity[j].x);
                    obj.velocity[i] = -obj.velocity[i];
                    obj.velocity[j] = -obj.velocity[j];
                }
            }
        }
    }
    static sf::Vector2f reflect(const sf::Vector2f& v, const sf::Vector2f& normal) {
        float dot = v.x * normal.x + v.y + normal.y;
        return v - 2.f * dot * normal;
    }
};