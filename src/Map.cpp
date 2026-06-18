#include "Map.hpp"
#include <fstream>
#include <iostream>
#include <cmath>

Map::Map(ResourceManager<sf::Texture>& rm) : wallSprite(rm.get("bin/assets/wall_0.png")),  groundSprite(rm.get("bin/assets/ground_3.png")), doorSprite(rm.get("bin/assets/door_0.png")), vineSprite(rm.get("bin/assets/vines_0.png")), fogSprite(rm.get("bin/assets/ground_0.png")),smashedGroundSprite(rm.get("bin/assets/ground_4.png"))
{
    // Inisialisasi grid dengan ukuran 50x50, diisi dengan 0 (lantai)
    grid.resize(50, std::vector<int>(50, 0));
    // gradient Texture
    ground_3 = &rm.get("bin/assets/ground_3.png");
    ground_2 = &rm.get("bin/assets/ground_2.png");
    ground_1 = &rm.get("bin/assets/ground_1.png");
}

bool Map::loadFromFile(const std::string& filePath) {
    std::ifstream mapFile(filePath);
    if (!mapFile.is_open()) {
        std::cerr << "Error: Gagal memuat " << filePath << std::endl;
        return false;
    }

    char ch;
    for (int y = 0; y < 50; ++y) {
        for (int x = 0; x < 50; ++x) {
            if (mapFile >> ch) {
                if (ch == '1')       grid[y][x] = 1; // Tembok
                else if (ch == 'E')  grid[y][x] = 2; // Exit
                else if (ch == '2')  grid[y][x] = 3; // Vines
                else                 grid[y][x] = 0; // Lantai
            }
        }
    }
    mapFile.close();

    // Jalankan ulang fungsi pengisian tekstur spritemu di sini agar visualnya di-refresh!
    return true;
}

void Map::draw(sf::RenderWindow& window, sf::Vector2i playerGridPos, float lanternOil) {
    // 1. Tentukan Radius Cahaya Berdasarkan Sisa Minyak Lentera
    float maxRadius = 0.f;
    int gradient1, gradient2, gradient3;

    if (lanternOil > 70.f) {
        maxRadius = 7.5f;  // Terang benderang (Radius ~7-8 petak)
        gradient1 = 2;
        gradient2 = 4;
        gradient3 = 7;
    } else if (lanternOil > 30.f) {
        maxRadius = 4.5f;  // Redup (Radius ~4 petak)
        gradient1 = 1;
        gradient2 = 2;
        gradient3 = 4;
    } else if (lanternOil > 0.f) {
        maxRadius = 2.2f;  // Sekarat (Radius ~2 petak)
        gradient1 = 1;
        gradient2 = -1;
        gradient3 = -1;
    } else {
        maxRadius = 2.2f;  // Sekarat (Radius ~2 petak)
        gradient1 = -1;
        gradient2 = 1;
        gradient3 = -1;
    }
    
    // 2. Loop rendering grid labirin
    for (int y = 0; y < 50; ++y) {
        for (int x = 0; x < 50; ++x) {
            // Hitung jarak petak saat ini (x, y) dengan koordinat Ana
            float distance = std::sqrt(std::pow(x - playerGridPos.x, 2) + std::pow(y - playerGridPos.y, 2));
            
            // Hitung posisi koordinat piksel untuk ubin saat ini
            sf::Vector2f tilePos(static_cast<float>(x * 32), static_cast<float>(y * 32));

            // 3. LOGIKA DUAL ASSET (LIT vs UNLIT)
            if (distance <= maxRadius) {
                // AREA TERANG: Gambar sprite asli sesuai dengan tipe id grid-nya
                if (grid[y][x] == 1) {
                    wallSprite.setPosition(tilePos);
                    // Gradient Logic
                    window.draw(wallSprite);
                } else if (grid[y][x] == 3) {
                    vineSprite.setPosition(tilePos);
                    window.draw(vineSprite);
                } else if (grid[y][x] == 2) {
                    doorSprite.setPosition(tilePos);
                    window.draw(doorSprite);
                } else if (grid[y][x] == 4){
                    smashedGroundSprite.setPosition(tilePos);
                    window.draw(smashedGroundSprite);
                } else {
                    // When 1-2 block
                    if(std::abs(x-playerGridPos.x) <= gradient1 && std::abs(y - playerGridPos.y) <= gradient1) groundSprite.setTexture(*ground_3);
                    else if(std::abs(x-playerGridPos.x) <= gradient2 && std::abs(y - playerGridPos.y) <= gradient2) groundSprite.setTexture(*ground_2);
                    else groundSprite.setTexture(*ground_1);
                    groundSprite.setPosition(tilePos);
                    window.draw(groundSprite);
                }
            } else {
                // AREA GELAP: Paksa gambar menggunakan fogSprite saja
                fogSprite.setPosition(tilePos);
                window.draw(fogSprite);
            }
        }
    }
}

bool Map::isWall(int tileX, int tileY) const {
    // Pengaman: Jika koordinat di luar array 50x50, anggap itu tembok agar Player tidak keluar dunia
    if (tileX < 0 || tileX >= 50 || tileY < 0 || tileY >= 50) {
        return true;
    }
    return grid[tileY][tileX] == 1;
}

bool Map::isVines(int tileX, int tileY) const {
    return grid[tileY][tileX] == 3;
}

bool Map::isExit(int tileX, int tileY) const {
    return grid[tileY][tileX] == 2;
}

void Map::clearVines(int tileX, int tileY) {
    if (tileX >= 0 && tileX < 50 && tileY >= 0 && tileY < 50) {
        if (grid[tileY][tileX] == 3) { 
            grid[tileY][tileX] = 0; 
            std::cout << "[MAP] Vines di grid (" << tileX << ", " << tileY << ") berhasil dibakar habis!" << std::endl;
        }
    }
}

void Map::smashGround(int centerGridX, int centerGridY, int radiusInTiles) {
    // Loop area kotak berukuran 7x7 sekeliling titik hantaman gada
    for (int y = centerGridY - radiusInTiles; y <= centerGridY + radiusInTiles; ++y) {
        for (int x = centerGridX - radiusInTiles; x <= centerGridX + radiusInTiles; ++x) {
            // Pengaman koordinat grid agar tidak out-of-bounds
            if (x >= 0 && x < 50 && y >= 0 && y < 50) {
                // Syarat: Hanya mengubah tanah kosong (angka 0), tidak merusak dinding (1) atau vines (3)
                if (grid[y][x] == 0) {
                    grid[y][x] = 4; 
                    tempTiles.push_back({x, y, 2.f}); // Setel durasi hancur selama 2 detik
                }
            }
        }
    }
}

void Map::updateTempTiles(float deltaTime) {
    for (auto it = tempTiles.begin(); it != tempTiles.end();) {
        it->timer -= deltaTime;
        if (it->timer <= 0.f) {
            // Kembalikan nilai grid ke 0 (Tanah Normal) setelah 2 detik
            grid[it->y][it->x] = 0;
            it = tempTiles.erase(it); // Hapus dari daftar pantauan
        } else {
            ++it;
        }
    }
}