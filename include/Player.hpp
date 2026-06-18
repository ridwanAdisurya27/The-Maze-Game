#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SFML/Graphics.hpp>
#include "ResourceManager.hpp"
#include "Map.hpp"

class Player {

private:
    sf::Sprite sprite;
    sf::Vector2f position;
    sf::IntRect textureRect;
    float speed;

    int currentFrame;       // Frame urutan ke berapa yang sedang aktif (0 sampai 5)
    int totalFrames;        // Total frame di sprite sheet (yaitu 6)
    float animationTimer;   // Penghitung akumulasi waktu Delta Time
    float switchTime;       // Durasi tiap frame muncul sebelum diganti (misal 0.1 detik)
    bool isMoving;

    // --- VARIABEL LENTERA BARU ---
    sf::Sprite lanternSprite;     
    sf::IntRect lanternRect;      
    int lanternFrame;             
    float lanternTimer;           
    float lanternSwitchTime;      
    float floatTimer;            

    const int maxBarWidth = 106; 
    const int barHeight = 5;

    // --- Bar Minyak
    float lanternOil;
    float oilDecayRate;
    sf::Sprite oilBorderSprite; 
    sf::Sprite oilBarSprite;    
    sf::IntRect oilBarRect;     

    // --- Bar Health
    sf::Sprite healthBorderSprite;
    sf::Sprite healthBarSprite;
    sf::IntRect healthBarRect;

    // Pointer Sprite 
    const sf::Texture* textureUp;
    const sf::Texture* textureDown;
    const sf::Texture* textureRight;

    // Status Karakter Ana
    float health;

public:
    // Melahirkan Ana wajib memanggil Texture dari ResourceManager
    Player(ResourceManager<sf::Texture>& rm);

    // Fungsi untuk memperbarui logika (input/pergerakan)
    void update(float deltaTime, const Map& map);

    // Fungsi untuk menggambar Ana ke jendela game
    void draw(sf::RenderWindow& window);

    // Fungsi untuk menggambar Bar Lentren
    void drawHUD(sf::RenderWindow& window);

    // Fungsi untuk memperbarui posisi Ana di tiap levelnya
    void setGridPosition(int tileX, int tileY);

    // Getter untuk kamera (sf::View) agar bisa mengunci posisi Ana
    sf::Vector2f getPosition() const;

    float getLanternOil() const { return lanternOil; }
    
    sf::Vector2i getGridPosition() const { 
        return sf::Vector2i(static_cast<int>(position.x / 32.f), static_cast<int>(position.y / 32.f)); 
    }
    // Fungsi untuk menambahkan hitbox gatter fuel
    void addFuelOil();
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    
    // Handle Fireball Cost
    void deductOilForFireball() {
    lanternOil -= 5.f;
    if (lanternOil < 0.f) lanternOil = 0.f;
    }
    // Fungsi Menerima Damage
    void takeDamage(int amount);
    // Fungsi Getter Health~
    int getHealth() const { return health; }
};

#endif