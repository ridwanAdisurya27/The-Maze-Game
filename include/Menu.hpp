#ifndef MENU_HPP
#define MENU_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "ResourceManager.hpp"

class Menu {
private:
    sf::Sprite background;
    sf::Sprite playButton;
    sf::Sprite optionButton;
    sf::Sprite title;

public:
    Menu(ResourceManager<sf::Texture>& rm);
    void draw(sf::RenderWindow& window);
    bool checkClick(sf::Vector2i mousePos);
};

#endif