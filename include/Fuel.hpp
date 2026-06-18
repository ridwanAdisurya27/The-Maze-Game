#pragma once
#include <SFML/Graphics.hpp>
#include "ResourceManager.hpp" // Menggunakan resource manager milikmu

class Fuel {
private:
    sf::Sprite sprite;
    sf::Vector2i gridPos;   // Koordinat dalam skala grid (0-49)
    sf::Vector2f basePos;   // Koordinat piksel murni sebagai acuan awal
    float floatTimer;       // Timer untuk efek mengapung (sinus)
    bool collected;         // Status apakah sudah diambil Ana

public:
    Fuel(ResourceManager<sf::Texture>& rm, sf::Vector2i gPos);
    
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    
    // Getter untuk kebutuhan logika di Game.cpp
    bool isCollected() const { return collected; }
    void setCollected() { collected = true; }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    sf::Vector2i getGridPos() const { return gridPos; }
};