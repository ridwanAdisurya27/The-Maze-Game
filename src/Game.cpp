#include "Game.hpp"
#include "ResourceManager.hpp"
#include "Fuel.hpp"
#include <iostream>
#include <algorithm>
#include <random>
#include <cmath>
#include <SFML/Audio.hpp>

Game::Game() : 
    window(sf::VideoMode({640u, 640u}), "The Maze - Sprint 1"),
    map(textures), 
    menu(textures), 
    player(textures),
    currentState(GameState::Menu), 
    fuelRespawnTimer(0.f),
    winSprite(textures.get("bin/assets/win_screen.png")),
    loseSprite(textures.get("bin/assets/lose_screen.png")),
    fireballSound(fireballBuffer),
    smashSound(smashBuffer),
    bossTheme(),
    casualTheme()
{
    window.setFramerateLimit(60); // mengatur batas FPS
    view.setSize({640.f, 640.f}); // mengatur ukuran view 
    view.setCenter({320.f, 320.f}); // Menempatkan kamera di pojok kiri atas
    winSprite.setPosition({70.f, 70.f});
    loseSprite.setPosition({0.f, 0.f});
    if (!fireballBuffer.loadFromFile("bin/assets/SFX/fireball.mp3")) {
        std::cout << "[ERROR] Gagal memuat SFX Fireball!" << std::endl;
    }
    if (!smashBuffer.loadFromFile("bin/assets/SFX/shaking_earth.mp3")) {
        std::cout << "[ERROR] Gagal memuat SFX Smash Gada!" << std::endl;
    }
    fireballSound.setBuffer(fireballBuffer);
    smashSound.setBuffer(smashBuffer);
    fireballSound.setVolume(70.f);
    smashSound.setVolume(85.f);
    if (!casualTheme.openFromFile("bin/assets/BGM/casual_theme.mp3")) {
        std::cout << "[ERROR] Gagal memuat BGM Labirin!" << std::endl;
    }
    casualTheme.setVolume(40.f);       
    casualTheme.setLooping(true); 
    if (!bossTheme.openFromFile("bin/assets/BGM/boss_theme.mp3")) {
        std::cout << "[ERROR] Gagal memuat BGM Boss!" << std::endl;
    }
    bossTheme.setVolume(40.f);     
    bossTheme.setLooping(true); 
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        float deltaTime = clock.restart().asSeconds();
        update(deltaTime);
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        // Menu Event Handling
        if (currentState == GameState::Menu) {
            if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
                    if (menu.checkClick(pixelPos)) {
                        currentState = GameState::Playing;
                        map.loadFromFile("bin/assets/Map_Pack/lvl_0.txt");
                        player.setGridPosition(13, 13);
                    }
                }
            }
        }

        // Fireball Left Click Handling
        if (currentState == GameState::Playing){
            if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left && player.getLanternOil() >= 5.f) {
                    
                    sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
                    // Konversi posisi klik layar ke koordinat koordinat dunia game murni
                    sf::Vector2f worldMousePos = window.mapPixelToCoords(pixelPos, view);
                    sf::Vector2f playerPos = player.getPosition();
                    
                    // Hitung vektor arah dan sudut rotasi proyektil
                    sf::Vector2f dir = worldMousePos - playerPos;
                    float length = std::sqrt(std::pow(dir.x, 2) + std::pow(dir.y, 2));
                    if (length != 0) dir /= length; // Normalisasi
                    
                    float angle = std::atan2(dir.y, dir.x) * 180.f / 3.14159265f;
                    
                    // Kurangi minyak dan panggil objek Fireball baru
                    player.deductOilForFireball();
                    fireballs.push_back(Fireball(textures, playerPos, dir, angle));
                    fireballSound.play();
                }
            }
        }
    }
}

void Game::update(float deltaTime){ 
    player.update(deltaTime, map);
    map.updateTempTiles(deltaTime);

    // Algoritma clamping camera (handle ujung map)
    sf::Vector2f playerPos = player.getPosition();
    int gridX = static_cast<int>(playerPos.x / 32.f);
    int gridY = static_cast<int>(playerPos.y / 32.f);
    float clampedX = std::clamp(playerPos.x, 320.f, 1280.f);
    float clampedY = std::clamp(playerPos.y, 320.f, 1280.f);
    view.setCenter({clampedX,clampedY});

    if (player.getHealth() <= 0) {
        currentState = GameState::Lose;
        std::cout << "[SYSTEM] GAME OVER: Ana gugur di dalam labirin." << std::endl;
        return;
    }
    static int currentLevel = 0;
    // logika Finish level
    if(currentLevel == 0 && fuels.empty() && currentState == GameState::Playing){
        spawnLevelFuels(3);
        casualTheme.play();
    }
    if (currentLevel == 0 && gridX == 35 && gridY == 34) {
        std::cout << "[SYSTEM] Tutorial Selesai! Berpindah ke Level 1..." << std::endl;
        currentLevel = 1;
        map.loadFromFile("bin/assets/Map_Pack/lvl_1.txt"); 
        player.setGridPosition(1, 1);           
        spawnLevelFuels(5);
    }
    else if (currentLevel == 1 &&  23 <= gridX && gridX <= 25 && gridY <= 25 && gridY >= 23) {
        std::cout << "[SYSTEM] Berpindah ke Level 2..." << std::endl;
        currentLevel = 2;
        map.loadFromFile("bin/assets/Map_Pack/lvl_2.txt");
        player.setGridPosition(1, 1); 
        spawnLevelFuels(8);
    }
    else if (currentLevel == 2 &&  23 <= gridX && gridX <= 25 && gridY <= 25 && gridY >= 23) {
        std::cout << "[SYSTEM] Berpindah ke Level 3..." << std::endl;
        currentLevel = 3;
        map.loadFromFile("bin/assets/Map_Pack/lvl_3.txt");
        boss = std::make_unique<Boss>(textures, sf::Vector2f(12 * 32, 12 * 32));
        player.setGridPosition(22, 34); 
        spawnLevelFuels(3);
        casualTheme.stop();
        bossTheme.play();

    }
    if(currentLevel == 3){
        fuelRespawnTimer += deltaTime;
        if (fuelRespawnTimer >= FUEL_RESPAWN_INTERVAL) {
            fuelRespawnTimer = 0.f;
            std::cout << "[TIMER] 20 Detik Berlalu! Mengisi ulang Fuel di Map..." << std::endl;
            spawnLevelFuels(5); 
        }
    }

    if (boss) {
        // Attack Skill
        bool wasCharging = (boss->getState() == BossState::Charging);

        boss->update(deltaTime, player.getPosition(), map);
        
        if (boss->isDead()) {
            currentState = GameState::Win;
            std::cout << "[SYSTEM] CONGRATULATIONS: Ksatria Vines Hancur, Kamu Menang!" << std::endl;
            return;
        }

        if (wasCharging && boss->getState() == BossState::Recovering) {
            sf::Vector2f bossPos = boss->getPosition();
            sf::Vector2f playerPos = player.getPosition();
            
            float hitDistance = std::sqrt(std::pow(bossPos.x - playerPos.x, 2) + std::pow(bossPos.y - playerPos.y, 2));
            smashSound.play();
            if (hitDistance <= 96.f) { 
                player.takeDamage(1);  
            }
        }
        
        for (auto& fireball : fireballs) {
            if (fireball.isActive() && fireball.getBounds().findIntersection(boss->getBounds()).has_value()) {
                fireball.destroyProyectile(); 
                boss->takeDamage(1.f);        
            }
        }
    }

    // Logika animasi item Fuel
    for (auto& fuel : fuels) {
        fuel.update(deltaTime);
    }

    // logika gatter
    for (auto& fuel : fuels) {
        if (!fuel.isCollected() && player.getBounds().findIntersection(fuel.getBounds()).has_value()) {
            fuel.setCollected();   
            player.addFuelOil();   
        }
    }

    // Fireball Render Logic
    for (auto& fireball : fireballs) {
        fireball.update(deltaTime, map);
    }
    fireballs.erase(
        std::remove_if(fireballs.begin(), fireballs.end(), [](const Fireball& f) { return !f.isActive(); }),
        fireballs.end()
    );
}

void Game::render() { 
    window.clear();
    if (currentState == GameState::Menu) {
        window.setView(view);
        menu.draw(window);
    } else if (currentState == GameState::Playing) {
        sf::Vector2i playerGridPos = player.getGridPosition();
        float oilLeft = player.getLanternOil();
        window.setView(view);
        map.draw(window, playerGridPos, oilLeft);
        for (auto& fuel : fuels) {
            fuel.draw(window);
        }
        for (auto& fireball : fireballs) {
            fireball.draw(window);
        }
        // Boss Render
        if (boss) {
            float maxRadius = 0.f;
            if (oilLeft > 70.f)       maxRadius = 7.5f;
            else if (oilLeft > 30.f)  maxRadius = 4.5f;
            else                      maxRadius = 2.2f; 
            sf::Vector2f bossPos = boss->getPosition();
            int bossGridX = static_cast<int>(bossPos.x / 32.f);
            int bossGridY = static_cast<int>(bossPos.y / 32.f);
            float distance = std::sqrt(std::pow(bossGridX - playerGridPos.x, 2) + std::pow(bossGridY - playerGridPos.y, 2));
            // hide boss if dont in lentern vision
            if (distance <= maxRadius) {
                boss->drawWarningZone(window);
                boss->draw(window);
            }
        }
        player.draw(window);

        // HUD Settings
        window.setView(window.getDefaultView()); 
        player.drawHUD(window);
        if(boss){
            boss->drawHUD(window);
        }
    } else if (currentState == GameState::Win) {
        window.setView(window.getDefaultView()); 
        window.draw(winSprite);
    }
    window.display();
}

void Game::spawnLevelFuels(int totalFuels) {
    fuels.clear(); 

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 48); 

    int spawnedCount = 0;
    int maxAttempts = 2000;
    int attempts = 0;

    while (spawnedCount < totalFuels && attempts < maxAttempts) {
        attempts++;
        int randX = dis(gen);
        int randY = dis(gen);

        // is Handle
        if (map.isWall(randX, randY) == true) continue; 
        if (map.isVines(randX, randY) == true) continue;
        if (map.isExit(randX, randY) == true) continue;

        
        bool distanceValid = true;
        for (const auto& existingFuel : fuels) {
            sf::Vector2i existingPos = existingFuel.getGridPos();
            float gridDistance = std::sqrt(std::pow(randX - existingPos.x, 2) + std::pow(randY - existingPos.y, 2));
            if (gridDistance < 7.f) {
                distanceValid = false;
                break;
            }
        }

        if (distanceValid) {
            fuels.push_back(Fuel(textures, sf::Vector2i(randX, randY)));
            spawnedCount++;
        }
    }

    for (size_t i = 0; i < fuels.size(); ++i) {
        sf::Vector2i gp = fuels[i].getGridPos();
        std::cout << "[FUEL #" << i << "] grid=(" << gp.x << "," << gp.y << ")" << std::endl;
    }
}