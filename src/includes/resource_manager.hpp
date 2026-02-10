#pragma once

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <map>
#include <string>
template <typename T> struct ResourceManager {
  using StrCstRef = const std::string &;

private:
  std::string prefix;
  std::map<T, sf::Font> fonts;
  std::map<T, sf::Texture> textures;
  static ResourceManager<T> instance;

public:
  bool registerFont(StrCstRef filename, const T &alias) {
    sf::Font font;
    if (font.openFromFile(prefix + filename)) {
      fonts[alias] = font;
      return true;
    }

    std::cout << "Failed to load font: " << filename << std::endl;
    return false;
  }

  bool registerTexture(StrCstRef filename, const T &alias) {
    sf::Texture texture;
    if (texture.loadFromFile(prefix + filename)) {
      textures[alias] = texture;
      return true;
    }

    std::cout << "Failed to load texture: " << filename << std::endl;
    return false;
  }

  sf::Sprite createSprite(const T &textureName, sf::Vector2f scale = sf::Vector2f(1.f, 1.f), sf::Vector2f origin = {}) {

    auto it = textures.find(textureName);
    if (it != textures.end()) {
      sf::Sprite sprite(it->second);
      sprite.setScale(scale);
      sprite.setOrigin(origin);
      return sprite;
    }

    // Create a fallback so the game doesn't crash
    // UGLY HACK:: 'static' so this texture lives forever and isn't destroyed
    // when the function ends
    static sf::Texture errorTexture;
    std::cout << "[ResourceManager] ERROR: Texture not found: " << textureName << std::endl;

    // Return a sprite using the empty dummy texture
    return sf::Sprite(errorTexture);
  }

  static void Initialize(const std::string &prefix) { instance.prefix = prefix; }

  static bool RegisterTexture(StrCstRef filename, const T &alias) { return instance.registerTexture(filename, alias); }

  static sf::Sprite CreateSprite(const T &texture, sf::Vector2f scale = sf::Vector2f(1.0f, 1.0f),
                                 sf::Vector2f origin = {}) {
    return instance.createSprite(texture, scale, origin);
  }
};

template <typename T> ResourceManager<T> ResourceManager<T>::instance;

// We define a specific type for String keys so we don't have to type
// <std::string> everywhere
using BaseManager = ResourceManager<std::string>;
