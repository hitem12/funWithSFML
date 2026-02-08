#include <gtest/gtest.h>

#include "code/objectGenerator.hpp"
TEST(resolveColision, FirstTest) {
    Objects object{.position{sf::Vector2f(1.f, 1.f), sf::Vector2f(1.f, 1.f)},
                   .velocity{sf::Vector2f(20.f, 1.f), sf::Vector2f(1.f, 1.f)},
                   .size{30.f, 30.f}};
    Objects objectExpected{.position{sf::Vector2f(1.f, 1.f), sf::Vector2f(1.f, 1.f)},
                           .velocity{sf::Vector2f(-20.f, -1.f), sf::Vector2f(-1.f, -1.f)},
                           .size{30.f, 30.f}};
    ObjectGenerator::resolveColision(object);
    EXPECT_EQ(object, objectExpected);
}