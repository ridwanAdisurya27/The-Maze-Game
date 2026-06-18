    #include "Boss.hpp"
    #include <iostream>
    #include <cmath>

    Boss::Boss(ResourceManager<sf::Texture>& rm, sf::Vector2f startPos)
        : speed(100.f),
        position(startPos),
        currentFrame(0),
        totalFrames(6),
        animationTimer(0.f),
        animationSpeed(0.12f),
        sprite(rm.get("bin/assets/Charachter/Knight/Walk_f.png")),

        // Boss Property
        healthBar(rm.get("bin/assets/boss_health_bar.png")),
        healthFrame(rm.get("bin/assets/boss_health_frame.png")),
        dying(false),
        dead(false),
        deathAlpha(255),
        health(100.f),
        currentState(BossState::Chasing),
        stateTimer(0.f),
        attackCooldown(0.f)
    {
        // alamat memory 3 arah
        textureUp    = &rm.get("bin/assets/Charachter/Knight/Walk_b.png"); // Belakang
        textureDown  = &rm.get("bin/assets/Charachter/Knight/Walk_f.png"); // Depan
        textureRight = &rm.get("bin/assets/Charachter/Knight/Walk_r.png"); // Kanan

        // 2. Setup kotak potong awal (0,0) ukuran 65x65
        sprite.setTextureRect(sf::IntRect({0, 0}, {bossWidth, bossHeight}));
        sprite.setOrigin({bossWidth / 2.f, static_cast<float>(bossHeight)});
        sprite.setPosition(position);

        // --- Health Settings Sprite ---
        healthBarRect = sf::IntRect({39,17}, {maxBarWidth, barHeight});
        healthBar.setTextureRect(healthBarRect);
        healthFrame.setPosition({214.f, 600.f});
        healthBar.setPosition({253.f,617.f});
        // --- Skill 1 : Melee Attack
        warningZone.setRadius(attackRadius);
        warningZone.setFillColor(sf::Color(255, 0, 0, 80)); // Merah transparan (Alpha 80)
        warningZone.setOrigin({attackRadius, attackRadius});  // Titik pusat di tengah lingkaran
    }

    void Boss::update(float deltaTime, sf::Vector2f playerPos, const Map& map) {
        if (dead) return;

        // Handler Animasi Kematian (White Fade Out)
        if (dying) {
            float fadeSpeed = 255.f / 1.0f; 
            float currentAlpha = static_cast<float>(deathAlpha) - fadeSpeed * deltaTime; 
            
            if (currentAlpha <= 0.f) {
                deathAlpha = 0; 
                dead = true;
            } else {
                deathAlpha = static_cast<int>(currentAlpha); 
                if (deathAlpha <= 0) {
                    dead = true;
                }
            }

            healthBarRect = sf::IntRect({39,17}, {0, barHeight}); 
            healthBar.setTextureRect(healthBarRect); 
            return; 
        }

        // Manajemen Hitung Mundur Cooldown Global Serangan Gada
        if (attackCooldown > 0.f) attackCooldown -= deltaTime;

        sf::Vector2f direction = playerPos - position;
        float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        
        bool isMovingBoss = false;
        bool faceLeft = false;
        int left = 0;
        int width = bossWidth;

        if (distance > 0.f) direction /= distance;
        switch (currentState) {
            case BossState::Chasing: {
                if (distance > 12.f) { 
                    position += direction * speed * deltaTime;
                    isMovingBoss = true;
                }

                // Memicu Serangan jika cooldown habis dan Ana berada di jangkauan pukulan
                if (attackCooldown <= 0.f && distance <= attackRadius + 15.f) {
                    currentState = BossState::Charging;
                    stateTimer = 0.f; 
                }
                break;
            }

            case BossState::Charging: {
                stateTimer += deltaTime;
                
                // Bos tetap berjalan membayangi Ana selama proses charge 3 detik
                if (distance > 12.f) {
                    position += direction * speed * deltaTime;
                    isMovingBoss = true;
                }
                warningZone.setPosition(position);

                if (stateTimer >= 3.0f) {
                    currentState = BossState::Recovering;
                    stateTimer = 0.f; 
                    isMovingBoss = false;

                    int bossGridX = static_cast<int>(position.x / 32.f);
                    int bossGridY = static_cast<int>(position.y / 32.f);
                    const_cast<Map&>(map).smashGround(bossGridX, bossGridY, 3);
                }
                break;
            }

            case BossState::Recovering: {
                stateTimer += deltaTime;
                isMovingBoss = false; 

                if (stateTimer >= 2.0f) {
                    currentState = BossState::Chasing;
                    attackCooldown = 5.f; 
                }
                break;
            }
        }
        if (isMovingBoss) {
            if (std::abs(direction.x) > std::abs(direction.y)) {
                sprite.setTexture(*textureRight);
                if (direction.x < 0.f) faceLeft = true;
            } else {
                if (direction.y < 0.f) sprite.setTexture(*textureUp);
                else sprite.setTexture(*textureDown);
            }

            animationTimer += deltaTime;
            if (animationTimer >= animationSpeed) {
                animationTimer -= animationSpeed;
                currentFrame = (currentFrame + 1) % totalFrames; 
            }

            if (faceLeft) {
                left = (currentFrame + 1) * bossWidth;
                width = -bossWidth;
            } else {
                left = currentFrame * bossWidth;
                width = bossWidth;
            }
        } else {
            currentFrame = 0;
            if (&sprite.getTexture() == textureRight && width < 0) {
                left = (currentFrame + 1) * bossWidth;
                width = -bossWidth;
            } else {
                left = 0;
                width = bossWidth;
            }
        }

        sprite.setTextureRect(sf::IntRect({left, 0}, {width, bossHeight}));
        sprite.setPosition(position);

        int newHealthWidth = static_cast<int>((health / 100.0f) * maxBarWidth);
        healthBarRect = sf::IntRect({39,17}, {newHealthWidth, barHeight});
        healthBar.setTextureRect(healthBarRect);
    }

    void Boss::takeDamage(float damageAmount) {
        if (dying || dead) return;

        health -= damageAmount;
        std::cout << "[BOSS] Terkena Fireball! Sisa Nyawa: " << health << "/100" << std::endl;

        if (health <= 0.f) {
            health = 0.f;
            dying = true; // Picu status animasi kematian kustom
        }
    }

    void Boss::draw(sf::RenderWindow& window) {
        if (dead) return;

        if (dying) {
            sprite.setColor(sf::Color(255, 255, 255, deathAlpha));
            window.draw(sprite);

            sf::RectangleShape whiteOverlay;
            sf::FloatRect bounds = sprite.getGlobalBounds();
            
            whiteOverlay.setPosition(bounds.position);
            whiteOverlay.setSize(bounds.size);
            whiteOverlay.setFillColor(sf::Color(255, 255, 255, deathAlpha)); // Efek flash putih sculptural
            
            window.draw(whiteOverlay);
        } else {
            sprite.setColor(sf::Color(255, 255, 255, 255));
            window.draw(sprite);
        }
    }


    void Boss::drawHUD(sf::RenderWindow& window){
        if (!dead) {
            window.draw(healthBar);
            window.draw(healthFrame);
        }
    }

    void Boss::drawWarningZone(sf::RenderWindow& window) {
        if (!dead && currentState == BossState::Charging) {
            window.draw(warningZone);
        }
    }

