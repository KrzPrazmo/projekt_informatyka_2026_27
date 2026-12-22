#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    static constexpr float WIDTH = 800.0f;
    static constexpr float HEIGHT = 600.0f;

    // Konfiguracja poziomu
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    Paletka m_p1;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver = false;
    bool m_won = false;

public:
    Game();

    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool isGameOver() const { return m_gameOver; } // wygrana lub przegrana
    bool hasWon() const { return m_won; }          // true = wygrana, false = przegrana

    // Zapis i odczyt stanu gry (przez klase GameState)
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};
