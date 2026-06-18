#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "ResourceManager.hpp"
#include "Map.hpp"

class Fireball {
private:
    sf::Sprite sprite;
    sf::Vector2f velocity;
    std::vector<sf::IntRect> animationFrames;
    size_t currentFrame;
    float animationTimer;
    float animationSpeed;
    bool active;

public:
    // Menerima posisi awal, vektor arah pergerakan, dan sudut rotasi proyektil
    Fireball(ResourceManager<sf::Texture>& rm, sf::Vector2f startPos, sf::Vector2f dir, float angleDegrees);
    
    void update(float deltaTime, Map& map);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    void destroyProyectile() { active = false; }
    bool isActive() const { return active; }
};