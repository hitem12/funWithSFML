#pragma once
#include <SFML/Graphics/CircleShape.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>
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
    static void stopAll(Objects& obj) {
        for (auto& v : obj.velocity) {
            v = sf::Vector2f(0.f, 0.f);
        }
    }
    static void updateState(Objects& obj) {
        std::vector<sf::Vector2f> newPositionState;
        std::vector<sf::Vector2f> newVelocityState;
        newPositionState.reserve(obj.position.size());
        newVelocityState.reserve(obj.velocity.size());
        constexpr sf::FloatRect gameField({0.f, 0.f}, {800.f, 600.f});
        for (auto const& [p, v, size] : std::views::zip(obj.position, obj.velocity, obj.size)) {
            auto newPosition = p + v;
            const bool overLeft =
                newPosition.x <=
                std::min(gameField.position.x, gameField.position.x + gameField.size.x);
            const bool overRight =
                (newPosition.x + 2 * size) >
                std::max(gameField.position.x, gameField.position.x + gameField.size.x);
            const bool overTop = newPosition.y <= std::min(gameField.position.y,
                                                           gameField.position.y + gameField.size.y);
            const bool overBottom =
                (newPosition.y + 2 * size) >
                std::max(gameField.position.y, gameField.position.y + gameField.size.y);
            if (!overLeft && !overRight && !overTop && !overBottom) {
                newPositionState.emplace_back(newPosition);
                newVelocityState.emplace_back(v);
            } else {
                if (overLeft || overRight) {
                    newPosition.x = std::clamp(newPosition.x, gameField.position.x,
                                               gameField.position.x + gameField.size.x - size);
                }
                if (overTop || overBottom) {
                    newPosition.y = std::clamp(newPosition.y, gameField.position.y,
                                               gameField.position.y + gameField.size.y - size);
                }
                newPositionState.emplace_back(newPosition);
                const int collisions = overBottom + overTop + overLeft + overRight;
                if (collisions > 1) {
                    newVelocityState.emplace_back(-v);
                    continue;
                }
                newVelocityState.emplace_back(
                    reflect(v, sf::Vector2f{overLeft || overRight ? 1.f : 0.f,
                                            overTop || overBottom ? 1.f : 0.f}));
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
                    obj.velocity[i] = -obj.velocity[i];
                    obj.velocity[j] = -obj.velocity[j];
                }
            }
        }
    }
    static sf::Vector2f reflect(const sf::Vector2f& lhs, const sf::Vector2f& rhs) {
        float dot = lhs.dot(rhs);
        auto normal = rhs.normalized();
        return lhs - 2.f * dot * normal;
    }
};