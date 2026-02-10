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

TEST(resolveColision, raiseVelocityTest) {
    Objects object{.position{sf::Vector2f(1.f, 1.f), sf::Vector2f(1.f, 1.f)},
                   .velocity{sf::Vector2f(20.f, 1.f), sf::Vector2f(1.f, 1.f)},
                   .size{30.f, 30.f}};
    Objects objectExpected{.position{sf::Vector2f(1.f, 1.f), sf::Vector2f(1.f, 1.f)},
                           .velocity{sf::Vector2f(30.f, 11.f), sf::Vector2f(11.f, 11.f)},
                           .size{30.f, 30.f}};
    ObjectGenerator::raiseVelocity(object, sf::Vector2f(10.f, 10.f));
    EXPECT_EQ(object, objectExpected);
}

TEST(resolveColision, reflectTest) {
    sf::Vector2f v{20.f, 1.f};
    sf::Vector2f normal{1.f, 0.f};
    sf::Vector2f expected{-20.f, 1.f};
    EXPECT_EQ(ObjectGenerator::reflect(v, normal), expected);
}

class updateStateReflectParamTest : public ::testing::TestWithParam<std::pair<Objects, Objects>> {};

TEST_P(updateStateReflectParamTest, updateStateReflectTest) {
    Objects object = GetParam().first;
    Objects objectExpected = GetParam().second;
    ObjectGenerator::updateState(object);
    EXPECT_EQ(object, objectExpected);
}
INSTANTIATE_TEST_SUITE_P(
    updateStateReflectTests, updateStateReflectParamTest,
    ::testing::Values(/* no colision */
                      std::make_pair(Objects{.position{sf::Vector2f(1.f, 1.f)},
                                             .velocity{sf::Vector2f(20.f, 1.f)},
                                             .size{30.f}},
                                     Objects{.position{sf::Vector2f(21.f, 2.f)},
                                             .velocity{sf::Vector2f(20.f, 1.f)},
                                             .size{30.f}}),
                      std::make_pair(Objects{.position{sf::Vector2f(771.f, 1.f)},
                                             .velocity{sf::Vector2f(20.f, 1.f)},
                                             .size{30.f}},
                                     Objects{.position{sf::Vector2f(770.f, 2.f)},
                                             .velocity{sf::Vector2f(-20.f, 1.f)},
                                             .size{30.f}}),
                      std::make_pair(Objects{.position{sf::Vector2f(1.f, 501.f)},
                                             .velocity{sf::Vector2f(20.f, -1.f)},
                                             .size{30.f}},
                                     Objects{.position{sf::Vector2f(21.f, 500.f)},
                                             .velocity{sf::Vector2f(20.f, -1.f)},
                                             .size{30.f}}),
                      /* corner colision */
                      std::make_pair(Objects{.position{sf::Vector2f(0.f, 0.f)},
                                             .velocity{sf::Vector2f(-20.f, 1.f)},
                                             .size{30.f}},
                                     Objects{.position{sf::Vector2f(0.f, 1.f)},
                                             .velocity{sf::Vector2f(20.f, 1.f)},
                                             .size{30.f}}),
                      std::make_pair(Objects{.position{sf::Vector2f(0.f, 0.f)},
                                             .velocity{sf::Vector2f(-2000.f, -3000.f)},
                                             .size{30.f}},
                                     Objects{.position{sf::Vector2f(0.f, 0.f)},
                                             .velocity{sf::Vector2f(2000.f, 3000.f)},
                                             .size{30.f}})));