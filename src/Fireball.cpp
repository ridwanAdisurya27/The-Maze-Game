#include "Fireball.hpp"
#include <cmath>

Fireball::Fireball(ResourceManager<sf::Texture>& rm, sf::Vector2f startPos, sf::Vector2f dir, float angleDegrees)
    : currentFrame(0), animationTimer(0.f), animationSpeed(0.08f), active(true), sprite(rm.get("bin/assets/Fireball.png"))
{
    struct CropPos { int x, y; };
    std::vector<CropPos> fireball_crop_position = {{0, 0}, {34, 13}, {38, 11}, {41, 7}, {43, 5}};
    int top = 24;
    int height = 14;
    int left_prev = 0;

    for (size_t i = 1; i < fireball_crop_position.size(); i++) {
        int left = left_prev + fireball_crop_position[i-1].x + fireball_crop_position[i].y;
        int width = fireball_crop_position[i].x;
        left_prev = fireball_crop_position[i-1].x + fireball_crop_position[i].y;

        animationFrames.push_back(sf::IntRect({left, top}, {width, height}));
    }

    sprite.setTextureRect(animationFrames[0]);
    sprite.setOrigin({0.f, height / 2.f});
    sprite.setPosition(startPos);
    
    // Terapkan konsep rotasi satu arah SFML 3.0
    sprite.setRotation(sf::degrees(angleDegrees));

    // Atur kecepatan laju bola api (misal: 400 piksel per detik)
    float speed = 400.f;
    velocity = dir * speed;
}

void Fireball::update(float deltaTime, Map& map) {
    if (!active) return;

    // 1. Gerakkan bola api maju ke depan
    sprite.move(velocity * deltaTime);

    // 2. Logika Animasi Siklus Frame berputar
    animationTimer += deltaTime;
    if (animationTimer >= animationSpeed) {
        animationTimer -= animationSpeed;
        currentFrame++;
        
        if (currentFrame < animationFrames.size()) {
            sprite.setTextureRect(animationFrames[currentFrame]);
        } else {
            // Jika animasi ledakan frame terakhir sudah habis, matikan fireball
            currentFrame = 0;
        }
    }

    // 3. Deteksi Tabrakan dengan Tembok Labirin
    sf::Vector2f currentPos = sprite.getPosition();
    int gridX = static_cast<int>(currentPos.x / 32.f);
    int gridY = static_cast<int>(currentPos.y / 32.f);
    
    if (map.isWall(gridX, gridY)) {
        active = false; // Hancur jika menabrak rintangan padat
    }

    // Vines Detection
    if (map.isVines(gridX, gridY)) {
        map.clearVines(gridX, gridY);
        active = false;
    }
}

void Fireball::draw(sf::RenderWindow& window) {
    if (active) {
        window.draw(sprite);
    }
}