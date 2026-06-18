#include "Player.hpp"
#include "Map.hpp" 
#include <iostream>
#include <algorithm>

// Menggunakan Member Initializer List untuk memberikan tekstur awal Ana
Player::Player(ResourceManager<sf::Texture>& rm)
    : position(48.f, 48.f),             // Koordinat awal Ana di dalam map
      speed(150.f),                     // Kecepatan berjalan (piksel per detik)
      currentFrame(0),
      totalFrames(6),
      animationTimer(0.f),
      switchTime(0.1f),
      isMoving(false),
      health(5.f),                        // Sesuai desain: 5 nyawa
      lanternOil(50.f),                
      oilDecayRate(1.5f),
      // Oil Sprite
      oilBorderSprite(rm.get("bin/assets/oil_frame.png")),
      oilBarSprite(rm.get("bin/assets/oil_bar.png")),
      sprite(rm.get("bin/assets/Charachter/Ana/Walk_f.png")),
      // Health Sprite
      healthBarSprite(rm.get("bin/assets/health_bar.png")),
      healthBorderSprite(rm.get("bin/assets/health_frame.png")),
      // Inisialisasi variabel lentera baru
      lanternFrame(0),
      lanternTimer(0.f),
      lanternSwitchTime(0.12f), // Kecepatan animasi api sedikit berbeda dari langkah kaki Ana agar natural
      floatTimer(0.f),
      lanternSprite(rm.get("bin/assets/lantern.png"))                         // Initialize sprite with default constructor
{
    // Asset pergerakan
    textureUp    = &rm.get("bin/assets/Charachter/Ana/Walk_b.png");
    textureDown  = &rm.get("bin/assets/Charachter/Ana/Walk_f.png");
    textureRight = &rm.get("bin/assets/Charachter/Ana/Walk_r.png");
    sprite.setTexture(*textureUp);

    // Fitur Cropping
    textureRect = sf::IntRect({18,13},{32,36});
    sprite.setTextureRect(textureRect);
    sprite.setOrigin({0.f, 0.f});
    sprite.setPosition(position);

    // --- Lantern Settings Sprite ---
    lanternSprite.setTexture(rm.get("bin/assets/lantern.png"));
    int lanternHeight = 10; 
    lanternRect = sf::IntRect({0, 0}, {10, lanternHeight});
    lanternSprite.setTextureRect(lanternRect);
    lanternSprite.setOrigin({0.f, 0.f});

    // --- Oil Settings Sprite ---
    oilBarRect = sf::IntRect({0, 0}, {maxBarWidth, barHeight});
    oilBarSprite.setTextureRect(oilBarRect);
    oilBorderSprite.setPosition({20.f, 20.f});
    oilBarSprite.setPosition({56.f, 34.f});
    
    // --- Health Settings Sprite ---
    healthBarRect = sf::IntRect({0,0}, {maxBarWidth, barHeight});
    healthBarSprite.setTextureRect(healthBarRect);
    healthBorderSprite.setPosition({20.f, 69.f});
    healthBarSprite.setPosition({56.f,85.f});
}

void Player::update(float deltaTime, const Map& map) {
    int left = 18;
    int width = 32;
    bool faceLeft = false;

    // Variabel untuk menyimpan seberapa jauh Ana INGIN bergerak di frame ini
    float moveX = 0.f;
    float moveY = 0.f;

    // 1. Ambil Input Keyboard dan tentukan Tekstur Arah
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        moveY -= speed * deltaTime;
        sprite.setTexture(*textureUp);
        isMoving = true;
        faceLeft = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        moveY += speed * deltaTime;
        sprite.setTexture(*textureDown);
        isMoving = true;
        faceLeft = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        moveX -= speed * deltaTime;
        sprite.setTexture(*textureRight);
        faceLeft = true;
        isMoving = true;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        moveX += speed * deltaTime;
        sprite.setTexture(*textureRight);
        isMoving = true;
        faceLeft = false;
    }

    // 2. EKSEKUSI PERGERAKAN X & COLLISION RESOLUTION (MERAPATKAN X)
    position.x += moveX;

    // Batas kotak fisik Ana untuk X: lebar 32 piksel
    if (moveX > 0.f) { // Bergerak ke Kanan
        int tileX = static_cast<int>((position.x + 32) / 32);
        int tileYTop = static_cast<int>((position.y + 4) / 32);       // +4 offset kepala
        int tileYBottom = static_cast<int>((position.y + 35) / 32);

        // Jika sisi kanan Ana menabrak tembok, dempetkan posisinya ke kiri tembok
        if (map.isWall(tileX, tileYTop) || map.isWall(tileX, tileYBottom) || map.isVines(tileX, tileYBottom) || map.isVines(tileX, tileYTop)) {
            position.x = static_cast<float>(tileX * 32) - 32;
        }
    }
    else if (moveX < 0.f) { // Bergerak ke Kiri
        int tileX = static_cast<int>(position.x / 32);
        int tileYTop = static_cast<int>((position.y + 4) / 32);
        int tileYBottom = static_cast<int>((position.y + 35) / 32);

        // Jika sisi kiri Ana menabrak tembok, dempetkan posisinya ke kanan tembok
        if (map.isWall(tileX, tileYTop) || map.isWall(tileX, tileYBottom) || map.isVines(tileX, tileYBottom) || map.isVines(tileX, tileYTop)) {
            position.x = static_cast<float>(tileX * 32) + 32;
        }
    }

    // 3. EKSEKUSI PERGERAKAN Y & COLLISION RESOLUTION (MERAPATKAN Y)
    position.y += moveY;

    // Batas kotak fisik Ana untuk Y: tinggi total 36, dikurangi 4px area kepala = 32px area badan
    if (moveY > 0.f) { // Bergerak ke Bawah
        int tileY = static_cast<int>((position.y + 36) / 32);
        int tileXLeft = static_cast<int>(position.x / 32);
        int tileXRight = static_cast<int>((position.x + 31) / 32);

        // Jika kaki Ana menabrak tembok bawah, dempetkan posisinya ke atas tembok
        if (map.isWall(tileXLeft, tileY) || map.isWall(tileXRight, tileY) || map.isVines(tileXLeft, tileY) || map.isVines(tileXRight, tileY)) {
            position.y = static_cast<float>(tileY * 32) - 36;
        }
    }
    else if (moveY < 0.f) { // Bergerak ke Atas
        int tileY = static_cast<int>((position.y + 4) / 32);
        int tileXLeft = static_cast<int>(position.x / 32);
        int tileXRight = static_cast<int>((position.x + 31) / 32);

        // Jika pundak Ana menabrak tembok atas, dempetkan posisinya ke bawah tembok
        if (map.isWall(tileXLeft, tileY) || map.isWall(tileXRight, tileY) || map.isVines(tileXLeft, tileY) || map.isVines(tileXRight, tileY)) {
            position.y = static_cast<float>(tileY * 32) + 32 - 4;
        }
    }

    // 4. Logika Hitung Timer Animasi (Tetap mempertahankan perhitungan motong milikmu)
    if (isMoving) {
        animationTimer += deltaTime;

        if (animationTimer >= switchTime) {
            animationTimer -= switchTime;
            currentFrame++;               
            
            if (currentFrame >= totalFrames) {
                currentFrame = 0; 
            }
        }
        // Trik Potongan Kotak milikmu
        if (faceLeft) {
            left = ((currentFrame * 2 + 1) * 32) + 18;
            width = -32;
        } else {
            left = left + currentFrame * 64;
            width = 32;
        }
    } 
    else {
        currentFrame = 0;
        if (&sprite.getTexture() == textureRight && textureRect.size.x < 0) {
            left = ((currentFrame * 2 + 1) * 32) + 18;
            width = -32;
        } else {
            left = 18;
            width = 32;
        }
    }

    // Pembatasan dunia global (Clamping Map 1600x1600)
    position.x = std::clamp(position.x, 0.f, 1600.f - 32.f);
    position.y = std::clamp(position.y, 0.f, 1600.f - 36.f);

    // Sinkronisasi akhir ke visual sprite
    textureRect = sf::IntRect({left,13},{width,36});
    sprite.setTextureRect(textureRect);
    sprite.setPosition(position);
    isMoving = false;

    // =================================================================
    // KODE DEBUGGING: Menampilkan Koordinat Grid Ana (0-49) di Console
    // =================================================================
    
    // 1. Konversi koordinat piksel (float) ke indeks grid (0-49) dengan dibagi 32
    int gridX = static_cast<int>(position.x / 32.f);
    int gridY = static_cast<int>(position.y / 32.f);

    // 2. Gunakan variabel static untuk mencatat posisi di frame sebelumnya
    static int lastGridX = -1;
    static int lastGridY = -1;

    // 3. Hanya cetak ke terminal JIKA Ana pindah ke petak yang berbeda
    if (gridX != lastGridX || gridY != lastGridY) {
        std::cout << "[DEBUG] Posisi Ana di Grid: (" << gridX << ", " << gridY << ")" << std::endl;
        
        // Cek jika Ana berhasil menyentuh Titik Finish 'E' (di kode kita nilainya 2)
        if (map.isWall(gridX, gridY) == false && gridX == 24 && gridY == 24) {
            std::cout << "[GAME] HORE! Ana mencapai Titik Finish E di pusat labirin!" << std::endl;
        }

        // Update posisi terakhir agar tidak nge-spam
        lastGridX = gridX;
        lastGridY = gridY;
    }

    // =================================================================
    // Lantern Animation Handler
    lanternTimer += deltaTime;
    if (lanternTimer >= lanternSwitchTime) {
        lanternTimer -= lanternSwitchTime;
        lanternFrame = (lanternFrame + 1) % 6; // Loop dari 0 sampai 5
    }

    lanternRect = sf::IntRect({lanternFrame * 20,0},{10,10});
    lanternSprite.setTextureRect(lanternRect);
    floatTimer += deltaTime * 4.f; // Nilai 4.f mengatur kecepatan mengapung
    float bobbingOffset = std::sin(floatTimer) * 3.f; // Nilai 3.f mengatur tinggi maksimum ayunan (3 piksel)
    float lanternX = position.x - 10.f - 3.f;
    float lanternY = position.y + 8.f + bobbingOffset;
    lanternSprite.setPosition({lanternX, lanternY});
    // =================================================================
    // LOGIKA DECAY & CROPPING MINYAK LENTERA

    if (lanternOil > 0.f) {
        lanternOil -= oilDecayRate * deltaTime;
    }
    if (lanternOil < 0.f) lanternOil = 0.f; 
    int newBarWidth = static_cast<int>((lanternOil / 100.f) * maxBarWidth);
    oilBarRect = sf::IntRect({0,0},{newBarWidth,5});
    oilBarSprite.setTextureRect(oilBarRect);

    // LOGIKA HEALTH BAR
    int newHealthWidth = static_cast<int>((health/5.f) * maxBarWidth);
    healthBarRect = sf::IntRect({1,1},{newHealthWidth,5});
    healthBarSprite.setTextureRect(healthBarRect);
}

void Player::setGridPosition(int tileX, int tileY) {
    position.x = static_cast<float>(tileX * 32);
    position.y = static_cast<float>(tileY * 32) - 4.f; 
    
    sprite.setPosition(position);
}

void Player::takeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0;
    std::cout << "[PLAYER] Ana terluka! Sisa Nyawa: " << health << "/5" << std::endl;
}

void Player::draw(sf::RenderWindow& window) {
    window.draw(sprite);
    window.draw(lanternSprite);
}

void Player::drawHUD(sf::RenderWindow& window) {
    window.draw(oilBarSprite);    
    window.draw(oilBorderSprite); 
    window.draw(healthBarSprite);
    window.draw(healthBorderSprite);
}

sf::Vector2f Player::getPosition() const {
    return position;
}

void Player::addFuelOil() {
    lanternOil += 50.f;
    if (lanternOil > 100.f) {
        lanternOil = 100.f;
    }
    std::cout << "[ITEM] Ana mengambil Fuel! Minyak sekarang: " << lanternOil << "%" << std::endl;
}