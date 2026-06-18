#ifndef RESOURCE_MANAGER_HPP
#define RESOURCE_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <map>
#include <memory>
#include <string>
#include <stdexcept>

template <typename T>
class ResourceManager {
private:
    std::map<std::string, std::unique_ptr<T>> resources; // menyimpan resource dengan string berisi nama spritenya dan unique_ptr nama alamatnya. dalam bentuk objek T 

public:
    T& get(const std::string& filename) {
        auto it = resources.find(filename); // mencari nama file
        if (it == resources.end()) { // melakukan pencarian apakah nama file di variabel it ada di map resources kalau tidak buat kan alamat khusus resources ini
            auto resource = std::make_unique<T>(); // membuat unique_ptr untuk resources baru
            if (!resource->loadFromFile(filename)) {
                throw std::runtime_error("Gagal memuat file: " + filename);
            }
            resources[filename] = std::move(resource); // assign ke map resources dengan key nama file dan isinya alamat dari pembuatan unique_ptr dari variabel resource
            return *resources[filename]; // mengembalikan alamat dari value
        }
        return *it->second; 
    }
};

#endif