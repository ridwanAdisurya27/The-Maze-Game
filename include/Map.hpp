#ifndef MAP_HPP
#define MAP_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "ResourceManager.hpp"


struct TempTile {
    int x, y;
    float timer;
};

class Map {
private:
    std::vector<std::vector<int>> grid;
    sf::Sprite wallSprite;
    sf::Sprite groundSprite;
    sf::Sprite doorSprite;
    sf::Sprite vineSprite;
    sf::Sprite fogSprite;
    const int tileSize = 32;

    // gradient Texture
    const sf::Texture* ground_3;
    const sf::Texture* ground_2;
    const sf::Texture* ground_1;

    // Skill 1 - Melee Attack
    std::vector<TempTile> tempTiles;
    sf::Sprite smashedGroundSprite;

public:
    Map(ResourceManager<sf::Texture>& rm);
    void draw(sf::RenderWindow& window, sf::Vector2i playerGridPos, float lanternOil);
    bool loadFromFile(const std::string& filePath);
    bool isWall(int tileX, int tileY) const;
    bool isVines(int tileX, int tileY) const;
    bool isExit(int tileX, int tileY) const;
    void clearVines(int tileX, int tileY);
    void smashGround(int centerGridX, int centerGridY, int radiusInTiles);
    void updateTempTiles(float deltaTime);
};

#endif