#pragma once
#include <SFML/Graphics.hpp>
#include "ResourceManager.hpp"
#include "Map.hpp"
#include <iostream>

enum class BossState { Chasing, Charging, Recovering };

class Boss {
private:
    sf::Sprite sprite;
    sf::Vector2f position;
    float speed;
    
    // --- POINTER TEKSTUR ARAH ---
    sf::Texture* textureUp;
    sf::Texture* textureDown;
    sf::Texture* textureRight;

    // --- Bar Healht
    const int maxBarWidth = 137;
    const int barHeight = 5;
    sf::Sprite healthBar;
    sf::Sprite healthFrame;
    sf::IntRect healthBarRect;

    // Variabel kontrol animasi
    int currentFrame;
    int totalFrames;
    float animationTimer;
    float animationSpeed;

    const int bossWidth = 65;
    const int bossHeight = 65;

    // --- VARIABEL HITBOX & KEMATIAN BARU ---
    float health;
    bool dying;
    bool dead;
    int deathAlpha; 

    // Skill Melee Attack
    BossState currentState;
    float stateTimer;
    float attackCooldown;
    
    sf::CircleShape warningZone; 
    const float attackRadius = 96.f; 

public:
    Boss(ResourceManager<sf::Texture>& rm, sf::Vector2f startPos);
    
    void update(float deltaTime, sf::Vector2f playerPos, const Map& map);
    void draw(sf::RenderWindow& window);
    void drawHUD(sf::RenderWindow& window);
    void takeDamage(float damageAmount);
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    bool isDead() const { return dead; }
    bool isDying() const { return dying; }
    BossState getState() const { return currentState; }
    void drawWarningZone(sf::RenderWindow& window);

    sf::Vector2f getPosition() const { return position; }
};