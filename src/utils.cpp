#include "utils.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <random>

std::random_device random_device;
std::mt19937 gen(0);

void resetRand() { gen = std::mt19937(0); }

float getRandRange(float width) {
  std::uniform_real_distribution<float> distr(-width, width);
  return distr(gen);
}

float getRandUnder(float width) {
  std::uniform_real_distribution<float> distr(0.0f, width);
  return distr(gen);
}

float getAngle(const sf::Vector2f &v) {
  if (getLength(v) == 0)
    return 0.f;

  const float angle = acos(v.x / getLength(v));
  return v.y > 0.f ? angle : -angle;
}

float dot(const sf::Vector2f &v1, const sf::Vector2f &v2) {
  return v1.x * v2.x + v1.y * v2.y;
}

float sign(const float f) { return f < 0.0f ? -1.f : 1.f; }

float sigm(const float f) { return 1.f / (1.f + exp(-f)); }

sf::RectangleShape getLine(const sf::Vector2f &point_1,
                           const sf::Vector2f &point_2, const float width,
                           const sf::Color &color) {
  const sf::Vector2f vec = point_2 - point_1;
  const float angle = getAngle(vec);
  const sf::Vector2f midpoint = point_1 + 0.5f * vec;
  const float dist = getLength(vec);

  sf::RectangleShape line(sf::Vector2f(width, dist));
  line.setOrigin(sf::Vector2f(width * 0.5f, dist * 0.5f));
  line.setRotation(sf::degrees(angle * RAD_TO_DEG - 90));
  line.setFillColor(color);
  line.setPosition(midpoint);
  return line;
}
