#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include "Fuel.hpp"
#include "ResourceManager.hpp"
#include "Map.hpp"
#include "Menu.hpp"
#include "Player.hpp"
#include "Fireball.hpp"
#include "Boss.hpp"

enum class GameState {
    Menu,
    Playing,
    Lose,
    Win
};

class Game {
private:
    sf::RenderWindow window; // jendela yang akan muncul dilayar
    ResourceManager<sf::Texture> textures; // texture apa saja yang akan di load
    Map map; // hasil peletakan sprite ke bentuk map
    Menu menu;
    Player player;
    sf::View view; // Kamera
    sf::Clock clock;
    GameState currentState;
    std::vector<Fuel> fuels;
    std::vector<Fireball> fireballs;
    std::unique_ptr<Boss> boss;
    sf::Sprite winSprite;
    sf::Sprite loseSprite;
    float fuelRespawnTimer;
    const float FUEL_RESPAWN_INTERVAL = 20.f;

    // --- BGM and SFX
    sf::SoundBuffer fireballBuffer;
    sf::Sound fireballSound;

    sf::SoundBuffer smashBuffer;
    sf::Sound smashSound;
    sf::Music casualTheme;
    sf::Music bossTheme;

    void processEvents();
    void update(float deltaTime);
    void spawnLevelFuels(int totalFuels);
    void render();
    void resetGame();
public:
    Game();
    void run();
};

#endif