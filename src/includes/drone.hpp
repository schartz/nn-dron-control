#pragma once

#include "smoke.hpp"
#include "unit_ai.hpp"
#include <SFML/System/Vector2.hpp>
#include <algorithm>
#include <cmath>
#include <vector>
const std::vector<uint64_t> architecture = {7, 9, 9, 4};

struct Drone : public AiUnit {
  struct Thruster {
    float power_ratio = 0.f;
    float angle = 0.f;
    float target_angle = 0.f;
    float max_angle = 0.5f * PI;
    float max_power = 3500.f;
    float angle_ratio = 0.f;

    void setAngle(float ratio) { target_angle = max_angle * std::max(-1.f, std::min(1.f, ratio)); }

    void setPower(float ratio) { power_ratio = std::max(0.0f, std::min(1.0f, ratio)); }
    float getPower() const { return power_ratio * max_power; }

    void update(float deltaTime) {
      const float speed = 2.f;
      angle += speed * (target_angle - angle) * deltaTime;
      angle_ratio = angle / max_angle;
    }
  };

  Thruster leftThruster, rightThruster;
  float thruster_offset = 35.0f;
  float radius = 20.0f;
  sf::Vector2f position;
  sf::Vector2f velocity;
  float angle = 0.0f;
  float angular_velocity = 0.0f;
  uint32_t index = 0;

  Drone(const sf::Vector2f pos) : AiUnit(architecture), position(pos) {};

  sf::Vector2f getThrust() const {
    const float angle_left = angle - leftThruster.angle - HALPFPI;
    const float angle_right = angle + rightThruster.angle - HALPFPI;

    sf::Vector2f thrust_left = sf::Vector2f(cos(angle_left), sin(angle_left) * leftThruster.getPower());
    sf::Vector2f thrust_right = sf::Vector2f(cos(angle_right), sin(angle_right)) * rightThruster.getPower();

    return thrust_left + thrust_right;
  }

  float getTorque() const {
    const float inertia_coefficient = 0.8;

    // torque = cross_product(lever_arm, thrust_vectro)
    // But we are in 2D. we can use a simpler version
    // torque = Force * Distance * sin(theta)

    // left thruster torque using cheat
    // cross product with (1,0) local
    const float angle_left = -leftThruster.angle - HALPFPI;
    const float left_torque =
        leftThruster.getPower() / thruster_offset * (cos(angle_left) * 0.0f - sin(angle_left) * 1.0f);

    // right thruster torque with cheat
    // cross product with (-1,0) local
    const float angle_right = rightThruster.angle - HALPFPI;
    const float right_torque =
        rightThruster.getPower() / thruster_offset * (cos(angle_right) * 0.0f - sin(angle_right) * -1.0f);

    return (left_torque + right_torque) * inertia_coefficient;
  }

  void update(float dt) {
    leftThruster.update(dt);
    rightThruster.update(dt);
    const sf::Vector2f gravity(0.0f, 1000.0f);

    velocity += (gravity + getThrust()) * dt;
    position += velocity * dt;
    angular_velocity += getTorque() * dt;
    angle += angular_velocity * dt;
  }

  // This connects the Neural Network output to the Thrusters
  void process(const std::vector<float> &outputs) override {
    leftThruster.setPower(0.5f * (outputs[0] + 1.0f));
    leftThruster.setAngle(outputs[1]);
    rightThruster.setPower(0.5f * (outputs[2] + 1.0f));
    rightThruster.setAngle(outputs[3]);
  }
};
