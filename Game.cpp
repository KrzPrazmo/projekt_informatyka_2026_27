#include "Game.h"
#include "GameState.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : m_p1(400.0f, 540.0f, 150.0f, 20.0f, 8.0f),
      m_pilka(400.0f, 350.0f, 4.0f, -3.0f, 8.0f)
{
    // Generowanie poziomu
    for (int y = 0; y < ILOSC_WIERSZY; y++)
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::update(sf::Time dt)
{
    // Mnożnik czasu: 1.0 = jedna klatka przy 60 FPS (ograniczony, żeby po lagu piłka nie "teleportowała się")
    const float k = std::min(dt.asSeconds() * 60.0f, 3.0f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_p1.moveLeft(k);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_p1.moveRight(k);
    }

    m_p1.clampToBounds(WIDTH);

    m_pilka.move(k);
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_p1)) {
        std::cout << "HIT PADDLE!\n";
    }

    // Kolizje z blokami
    for (auto& blok : m_bloki) {
        if (m_pilka.collideStone(blok)) {
            break; // Odbicie od jednego bloku na klatkę
        }
    }

    // Usuwanie zniszczonych bloków z wektora
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(), [](const Stone& s) {
            return s.isDestroyed();
        }),
        m_bloki.end()
    );

    // Wygrana: wszystkie bloki zniszczone
    if (m_bloki.empty()) {
        std::cout << "WYGRANA!\n";
        m_won = true;
        m_gameOver = true;
        return;
    }

    // Przegrana: piłka spadła pod paletkę
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS: KONIEC GRY\n";
        m_gameOver = true;
    }
}

void Game::render(sf::RenderTarget& target)
{
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }

    m_p1.draw(target);
    m_pilka.draw(target);
}

bool Game::saveToFile(const std::string& filename) const
{
    GameState stan;
    stan.capture(m_p1, m_pilka, m_bloki);
    return stan.saveToFile(filename);
}

bool Game::loadFromFile(const std::string& filename)
{
    GameState stan;
    if (!stan.loadFromFile(filename))
        return false;

    stan.apply(m_p1, m_pilka, m_bloki, sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y));
    m_gameOver = false;
    m_won = false;
    return true;
}
