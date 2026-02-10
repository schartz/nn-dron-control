#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/System/Vector2.hpp"
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>
constexpr float PI = 3.14159265f;
constexpr float HALPFPI = PI * 0.5f;
constexpr float RAD_TO_DEG = 57.2958f;

// random number utils
void resetRand();
float getRandRange(float width);
float getRandUnder(float width);

// vector math utils
float dot(const sf::Vector2f &v1, const sf::Vector2f &v2);
float getAngle(const sf::Vector2f &v);
float sign(const float f);
float sigm(const float f); // fermi function. Gives an approx log of a value
template <typename T> float getLength(const sf::Vector2<T> &v) {
  return std::sqrt(v.x * v.x + v.y * v.y);
}

// graphics utils
sf::RectangleShape getLine(const sf::Vector2f &point_1,
                           const sf::Vector2f &point_2, const float width,
                           const sf::Color &color);

// template casting helper
template <typename T, typename U> T as(const U &u) { return static_cast<T>(u); }

template <typename T>
T clamp(const T &min_val, const T &max_val, const T &value) {
  return std::min(max_val, std::max(min_val, value));
}

// string formating helper
template <typename T>
std::string toString(const T &stringable, const uint8_t decimals = 2) {
  std::stringstream stringstream;
  stringstream << std::setprecision(decimals) << std::fixed;
  stringstream << stringable;
  return stringstream.str();
}
