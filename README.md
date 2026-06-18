# About
The Maze game adalah sebuah game RPG dimana kita berperan sebagai seorang petualang yang mencari harta karun di sebuah labirin bawah tanah. akan ada 4 level dengan kesulitan berbeda-beda. lalu di level terakhir akan melawan seorang boss. mekanik adalah menggunakan WASD untuk mengatur pergerakan dari karakter dan klik kiri mouse untuk mengeluarkan bola api. akan ada sebuah item collectible yaitu minyak untuk menambah kapasitas minyak untuk lentera.

## Prerequisites
- Dikarenakan Musik menggunakan musik berhak-cipta (boss_theme.mp3) maka perlu musik lain, anda bisa menambahkannya dan jangan lupa memberikan nama boss_theme pada musik tersebut
- Install SFML 3.0
  - Ambil seluruh file didalam bin folder dan letakkan di bin folder
  -  Ambil seluruh file didalam SFML folder dan masukkan ke include folder
  -  Ambil Seluruh *.a file didalam lib dan masukkan ke folder lib
- Create a Configuration to access the SFML file, included a SFML folder path in c_cpp_properties.json 
- Make sure you using gcc 14.2.0 (look at SFML website)


## How to Run Game
Compile with this code

`g++ -std=c++20 src/main.cpp src/Map.cpp src/Menu.cpp src/Game.cpp src/player.cpp src/Fuel.cpp src/Fireball.cpp src/Boss.cpp -o bin/game.exe -Iinclude -Llib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio`

Run with this code 
```cd bin .\game```

## Fungsi-Fungsi tiap Header
- ResourcesManager.hpp = berfungsi untuk mengatur pengelolaan sprite didalam game. dia menyimpan semua
desain spirte dalam bentuk map di Map::resources dengan struktur key = "file name"; value = "unique_ptr"
- Player.hpp = class player
- Menu.hpp = class untuk tampilan awal game
- Map.hpp = class untuk generate maps
- Game.hpp = superclass yang mengatur sistem rendering, eventlistener dan time didalam game
- Fuel.hpp = class untuk spawning item minyak
- fireball.hpp = class untuk bola api dari player
- Boss.hpp = class boss