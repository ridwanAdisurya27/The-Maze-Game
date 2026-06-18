#include "Menu.hpp"

Menu::Menu(ResourceManager<sf::Texture>& rm) : background(rm.get("bin/assets/menu_wall.png")), playButton(rm.get("bin/assets/btn_play.png")), optionButton(rm.get("bin/assets/btn_options.png")), title(rm.get("bin/assets/menu_title.png"))
{
  background.setPosition({0.f,0.f});
  playButton.setPosition({192,320});
  title.setPosition({0,160});
}

void Menu::draw(sf::RenderWindow& window) {
  // render wallpaper 
  window.draw(background);
  window.draw(playButton);
  window.draw(title);
}

bool Menu::checkClick(sf::Vector2i mousePos) {
    // Mengonversi posisi mouse (int) ke float karena GlobalBounds menggunakan float
    sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    
    // Boundary Checking: Apakah posisi mouse berada di dalam kotak teks tombol?
    if (playButton.getGlobalBounds().contains(mousePosF)) {
        return true; // Klik berhasil mengenai tombol!
    }
    
    return false; // Klik di luar tombol
}