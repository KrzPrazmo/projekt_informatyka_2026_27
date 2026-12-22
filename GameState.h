#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

// Minimalne dane potrzebne do odtworzenia bloku
struct BlockData {
    float x, y;
    int hp;
};

// "Zdjecie" (snapshot) gry: same dane, bez rysowania i kolizji
class GameState {
private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

public:
    // Przepisuje dane z biezacych obiektow gry do pol GameState
    void capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones);

    // Zapis / odczyt pliku tekstowego
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

    // Przepisuje wczytane dane do rzeczywistych obiektow gry
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const;
};
