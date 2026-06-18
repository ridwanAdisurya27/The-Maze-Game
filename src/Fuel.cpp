#include "Fuel.hpp"
#include <cmath>

Fuel::Fuel(ResourceManager<sf::Texture>& rm, sf::Vector2i gPos) 
    : gridPos(gPos), floatTimer(0.f), collected(false), sprite(rm.get("bin/assets/fuel.png"))
{
    // Set titik pusat origin sprite di tengah bawah agar efek mengapungnya seimbang
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin({bounds.size.x / 2.f, bounds.size.y / 2.f});

    // Konversi koordinat grid ke koordinat piksel dunia game (ditambah 16 agar pas di tengah petak)
    basePos.x = static_cast<float>(gridPos.x * 32) + 16.f;
    basePos.y = static_cast<float>(gridPos.y * 32) + 16.f;
    
    sprite.setPosition(basePos);
}

void Fuel::update(float deltaTime) {
    if (collected) return;

    // Animasi mengapung menggunakan gelombang Sinus
    floatTimer += deltaTime * 3.5f; // Kecepatan mengapung
    float bobbingOffset = std::sin(floatTimer) * 4.f; // Jarak ayunan naik-turun (4 piksel)

    sprite.setPosition({basePos.x, basePos.y + bobbingOffset});
}

void Fuel::draw(sf::RenderWindow& window) {
    if (!collected) {
        window.draw(sprite);
    }
}