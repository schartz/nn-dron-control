#pragma once
#include "drone.hpp"
#include "resource_manager.hpp"
#include "smoke.hpp"
#include <SFML/Graphics.hpp>

struct DroneRenderer {
  sf::Sprite flame_sprite;
  sf::Sprite smoke_sprite;

  // Helper: Registers texture first, THEN returns the sprite.
  // This allows us to satisfy the "Sprite must have texture at birth" rule
  // inside the initializer list.
  static sf::Sprite loadAndInit(const std::string &file, const std::string &alias, sf::Vector2f origin,
                                sf::Vector2f scale) {
    BaseManager::RegisterTexture(file, alias);
    return BaseManager::CreateSprite(alias, scale, origin);
  }

  DroneRenderer()
      : flame_sprite(loadAndInit("flame.png", "T_flame", sf::Vector2f(118.0f, 67.0f), sf::Vector2f(0.15f, 0.15f))),
        smoke_sprite(loadAndInit("smoke.png", "T_smoke", sf::Vector2f(126.0f, 134.0f), sf::Vector2f(1.0f, 1.0f))) {
    // Constructor body is now empty because initialization happens above!
  }

  // Helper to draw a single thruster (arm + flame)
  void drawThruster(const Drone::Thruster &thruster, const Drone &drone, sf::RenderTarget &target, sf::Color color,
                    bool is_right_thruster) {
    const float offset_dir = (is_right_thruster ? 1.0f : -1.0f);
    const float thruster_width = 14.0f;
    const float thruster_height = 32.0f;

    const float current_angle = drone.angle + offset_dir * thruster.angle;

    const sf::Vector2f drone_dir(cos(drone.angle), sin(drone.angle));
    const sf::Vector2f drone_normal(-sin(drone.angle), cos(drone.angle));
    const sf::Vector2f thruster_dir(cos(current_angle + HALPFPI), sin(current_angle + HALPFPI));

    sf::Vector2f position = drone.position + offset_dir * (drone.radius + drone.thruster_offset) * drone_dir;

    // 1. Draw the connecting arm
    sf::Vector2f on_body_position = drone.position + 20.0f * offset_dir * drone_dir - 12.0f * drone_normal;
    sf::Vector2f arm_vector = position - 7.0f * thruster_dir - on_body_position;

    float arm_length = getLength(arm_vector);
    float arm_angle = getAngle(arm_vector);

    sf::RectangleShape arm(sf::Vector2f(arm_length, 4.0f));
    arm.setOrigin(sf::Vector2f(0.0f, 2.0f));
    arm.setPosition(on_body_position);
    arm.setRotation(sf::degrees(arm_angle * RAD_TO_DEG));
    arm.setFillColor(sf::Color(100, 100, 100));
    target.draw(arm);

    // 2. Draw the Flame
    const float rand_pulse = (1.0f + (rand() % 10) * 0.05f);
    flame_sprite.setPosition(position + 0.5f * thruster_height * thruster_dir);
    // Ensure scale is Vector2f
    flame_sprite.setScale(
        sf::Vector2f(0.15f * thruster.power_ratio * rand_pulse, 0.15f * thruster.power_ratio * rand_pulse));
    flame_sprite.setRotation(sf::degrees(current_angle * RAD_TO_DEG));
    target.draw(flame_sprite);

    // 3. Draw the Thruster head
    sf::RectangleShape head(sf::Vector2f(thruster_width, thruster_height));
    head.setOrigin(sf::Vector2f(thruster_width * 0.5f, thruster_height * 0.5f));
    head.setFillColor(color);
    head.setPosition(position);
    head.setRotation(sf::degrees(current_angle * RAD_TO_DEG));
    target.draw(head);
  }

  void draw(const Drone &drone, sf::RenderTarget &target, sf::Color color = sf::Color::White) {
    // 1. Draw connecting bar
    const float drone_width = drone.radius + drone.thruster_offset;
    sf::RectangleShape bar(sf::Vector2f(2.0f * drone_width, 6.0f));
    bar.setOrigin(sf::Vector2f(drone_width, 3.0f));
    bar.setPosition(drone.position);
    bar.setRotation(sf::degrees(drone.angle * RAD_TO_DEG));
    bar.setFillColor(sf::Color(70, 70, 70));
    target.draw(bar);

    // 2. Draw Thrusters
    drawThruster(drone.leftThruster, drone, target, color, false);
    drawThruster(drone.rightThruster, drone, target, color, true);

    // 3. Draw Main Body
    const float r = drone.radius * 1.25f;
    const uint32_t quality = 24;
    sf::VertexArray body(sf::PrimitiveType::TriangleFan, quality + 2);

    body[0].position = drone.position;
    body[0].color = sf::Color(30, 30, 30);

    const float da = 2.0f * PI / float(quality);
    for (uint32_t i = 1; i <= quality + 1; ++i) {
      const float angle = drone.angle - (i - 1) * da;
      body[i].position = drone.position + r * sf::Vector2f(cos(angle), sin(angle));
      body[i].color = color;
    }
    target.draw(body);
  }
};
