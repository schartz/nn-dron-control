#include "drone.hpp"
#include "number_generator.hpp"
#include "renderer.hpp"
#include "resource_manager.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/ContextSettings.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>
#include <cstdint>
#include <optional>

int main() {
  std::cout << "[MAIN] Starting program..." << std::endl;
  NumberGenerator<>::initialize();
  const uint32_t window_width = 1600;
  const uint32_t window_height = 900;

  sf::ContextSettings settings;
  settings.antiAliasingLevel = 8;

  std::cout << "[MAIN] Creating Window..." << std::endl;
  sf::RenderWindow window(sf::VideoMode({window_width, window_height}), "NN Drone", sf::Style::Default,
                          sf::State::Windowed, settings);
  window.setFramerateLimit(60);

  std::string resPath = "../resources/";
  std::cout << "[MAIN] Initializing BaseManager with path: " << resPath << std::endl;
  BaseManager::Initialize(resPath);

  std::cout << "[MAIN] Creating Drone logic..." << std::endl;
  Drone drone(sf::Vector2f(window_width / 2.f, window_height / 2.f));
  std::cout << "[MAIN] Creating Drone logic..." << std::endl;

  std::cout << "[MAIN] Creating DroneRenderer (Loading textures)..." << std::endl;
  DroneRenderer renderer;
  std::cout << "[MAIN] DroneRenderer created." << std::endl;

  sf::Clock clock;
  std::cout << "[MAIN] Entering main loop..." << std::endl;
  while (window.isOpen()) {
    float dt = clock.restart().asSeconds();
    if (dt > 0.1f)
      dt = 0.f; // prevents very large time jumps is program hangs.

    while (const std::optional<sf::Event> event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      } else if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
        if (keyPressed->code == sf::Keyboard::Key::Escape) {
          window.close();
        }

        // Press R to reset the drone position
        if (keyPressed->code == sf::Keyboard::Key::R) {
          drone.position = sf::Vector2f(window_width / 2.f, window_height / 2.f);
          drone.velocity = sf::Vector2f(0.f, 0.f);
          drone.angle = 0.f;
          drone.angular_velocity = 0.f;
        }
      }
    }

    // Left Thruster (Left Arrow)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
      drone.leftThruster.setPower(1.0f);
    else
      drone.leftThruster.setPower(0.0f);

    // Right Thruster (Right Arrow)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
      drone.rightThruster.setPower(1.0f);
    else
      drone.rightThruster.setPower(0.0f);

    // Vector Thrusting(Rotate thrusters with A / D)
    float target_angle = 0.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
      target_angle = 1.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
      target_angle = -1.0f;

    drone.leftThruster.setAngle(target_angle);
    drone.rightThruster.setAngle(target_angle);

    // 4. Update Physics
    drone.update(dt);

    // 5. Draw
    window.clear(sf::Color(30, 30, 30));

    // Draw floor for reference
    sf::RectangleShape floor(sf::Vector2f(float(window_width), 20.0f));
    floor.setPosition({0.0f, window_height - 20.0f});
    floor.setFillColor(sf::Color(100, 100, 100));
    window.draw(floor);

    // Draw Drone
    renderer.draw(drone, window, sf::Color::Cyan);

    window.display();
  }
  return 0;
}
