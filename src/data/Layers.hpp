#pragma once
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/View.hpp>
#include <flat_set>
#include <print>
#include <vector>
namespace vfun {
struct Objects {
    std::vector<sf::Vector2f> position;
    std::vector<sf::Vector2f> velocity;
    std::vector<float> size;
    sf::Color color;
    // bool operator==(const Objects&) const = default;
};

struct Layer {
    int zIndex;
    mutable sf::View view;
    mutable sf::IntRect clickArea;
    mutable Objects objects;
};
struct Comparator {
    using is_transparent = void;
    bool operator()(const Layer& a, const Layer& b) const {
        return a.zIndex < b.zIndex;
    }
    bool operator()(const Layer& a, int b_id) const {
        return a.zIndex < b_id;
    }
    bool operator()(int a_id, const Layer& b) const {
        return a_id < b.zIndex;
    }
};
struct Layers {
    std::flat_set<Layer, struct Comparator> layers;
};
inline bool operator==(const Objects& lhs, const Objects& rhs) {
    return (lhs.position == rhs.position && lhs.velocity == rhs.velocity && rhs.size == lhs.size &&
            lhs.color == rhs.color);
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const sf::Vector2<T>& v) {
    return os << std::to_string(v.x) << ", " << std::to_string(v.y);
}
inline std::ostream& operator<<(std::ostream& os, const Objects& obj) {
    for (size_t i = 0; i < obj.position.size(); ++i) {
        os << "pos: " << obj.position[i] << " v: " << obj.velocity[i]
           << " size:" << std::to_string(obj.size[i]);
    }
    return os;
}
};  // namespace vfun