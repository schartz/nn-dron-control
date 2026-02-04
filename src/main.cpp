#include "resource_manager.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>

int main() {
  const uint32_t window_width = 1000;
  const uint32_t window_height = 800;
  sf::RenderWindow window(sf::VideoMode({window_width, window_height}), "Auto pilot dron RL");

  // bit of a performance help in debug
  window.setFramerateLimit(60);

  // init resources
  BaseManager::Initialize("../resources/");

  // load assets
  if (!BaseManager::RegisterTexture("flame.png", "T_flame")) {
    std::cout << "Error: Could not find flame.png in resources folder!!" << std::endl;
  }
  if (!BaseManager::RegisterTexture("smoke.png", "T_smoke")) {
    std::cout << "Error: Could not find smoke.png in resources folder!!" << std::endl;
  }

  // make sprites with these texture assets
  sf::Sprite testSprite = BaseManager::CreateSprite("T_flame", sf::Vector2f(0.5f, 0.5f));
  testSprite.setPosition(sf::Vector2f(window_width / 2.f, window_height / 22.f));

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>())
        window.close();
    }

    testSprite.rotate(sf::degrees(1.f));
    window.clear(sf::Color(50, 50, 50));
    window.draw(testSprite);
    window.display();
  }

  //   sf::CircleShape shape(100.f);
  //   shape.setFillColor(sf::Color::Green);
  //
  //   while (window.isOpen()) {
  //     while (const std::optional event = window.pollEvent()) {
  //       if (event->is<sf::Event::Closed>())
  //         window.close();
  //     }
  //
  //     window.clear();
  //     window.draw(shape);
  //     window.display();
  //   }

  return 0;
}
