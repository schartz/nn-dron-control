#pragma once

#include "utils.hpp"
#include <SFML/Graphics.hpp>

struct Smoke {
  sf::Vector2f position;
  sf::Vector2f direction;
  float speed;
  float scale;
  float max_lifetime;
  float lifetime;
  float angle_var;
  float angle;

  Smoke(sf::Vector2f pos, sf::Vector2f dir, float speed_, float scale_, float duration)
      : position(pos), direction(dir), speed(speed_), angle(getRandUnder(2.0f * PI)),
        scale(0.25f + scale_ * (0.25f + getRandUnder(1.0f))), max_lifetime(duration), lifetime(0.0f),
        angle_var(1.0f * (getRandUnder(2.0f) - 1.0f)) {}

  void update(float deltaTime) {
    lifetime += deltaTime;
    scale *= 1.f + 5.f * deltaTime;
    position += (speed * direction * deltaTime) / scale;
  }
};
