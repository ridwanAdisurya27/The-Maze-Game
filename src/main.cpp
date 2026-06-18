#include "Game.hpp"
#include <SFML/Graphics.hpp>

int main() {
    try {
        Game game;
        game.run();
    } catch (const std::exception& e) {
        // Menangani error jika file asset tidak ditemukan
        return -1;
    }
    return 0;
}