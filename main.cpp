#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Game.h"
#include "Menu.h"

// Stan aplikacji (nazwa AppState, bo GameState to klasa przechowujaca zrzut gry)
enum class AppState { Menu, Playing, GameOver, Scores, Exiting };

// Ustawia tekst na srodku okna (z przesunieciem w pionie)
static void wysrodkuj(sf::Text& text, const sf::RenderWindow& window, float przesuniecieY)
{
    const sf::FloatRect b = text.getLocalBounds();
    text.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    text.setPosition({window.getSize().x / 2.f, window.getSize().y / 2.f + przesuniecieY});
}

int main()
{
    const std::string PLIK_ZAPISU = "zapis.txt";

    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game; // Załaduje bloki, paletkę itp.
    sf::Clock clock;
    AppState currentState = AppState::Menu;

    // Ekran końca gry: przyciemnienie + napis wygrana/przegrana + podpowiedź
    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
        std::cout << "Nie udalo sie wczytac arial.ttf (napisy konca gry nie beda widoczne).\n";

    sf::Text koniecText(font, "", 64);
    sf::Text podpowiedzText(font, "Enter - powrot do menu", 24);
    podpowiedzText.setFillColor(sf::Color::White);

    sf::RectangleShape przyciemnienie(sf::Vector2f(window.getSize()));
    przyciemnienie.setFillColor(sf::Color(0, 0, 0, 150));

    while (window.isOpen())
    {
        sf::Time dt = clock.restart();

        // Obsługa zdarzeń
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == AppState::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                        menu.przesunG();
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                        menu.przesunD();
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        switch (menu.getSelectedItem())
                        {
                        case 0: // Nowa gra
                            game = Game();
                            currentState = AppState::Playing;
                            break;
                        case 1: // Wczytaj grę
                            if (game.loadFromFile(PLIK_ZAPISU))
                            {
                                std::cout << "Gra wczytana!\n";
                                currentState = AppState::Playing;
                            }
                            else
                            {
                                std::cout << "Nie udalo sie wczytac gry (brak lub uszkodzony plik "
                                          << PLIK_ZAPISU << ").\n";
                            }
                            break;
                        case 2: // Ostatnie wyniki
                            currentState = AppState::Scores;
                            break;
                        case 3: // Wyjście
                            currentState = AppState::Exiting;
                            break;
                        }
                    }
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                {
                    // ESC w grze, w wynikach lub na ekranie końca gry wraca do menu
                    currentState = AppState::Menu;
                }
                else if (currentState == AppState::GameOver &&
                         keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                {
                    currentState = AppState::Menu;
                }
                else if (currentState == AppState::Playing &&
                         keyPressed->scancode == sf::Keyboard::Scancode::F5)
                {
                    if (game.saveToFile(PLIK_ZAPISU))
                        std::cout << "Gra zapisana!\n";
                    else
                        std::cout << "Blad zapisu gry!\n";
                }
            }
        }

        // Logika update
        if (currentState == AppState::Playing)
        {
            game.update(dt);

            if (game.isGameOver())
            {
                if (game.hasWon())
                {
                    koniecText.setString("WYGRALES!");
                    koniecText.setFillColor(sf::Color::Green);
                }
                else
                {
                    koniecText.setString("PRZEGRALES!");
                    koniecText.setFillColor(sf::Color::Red);
                }
                wysrodkuj(koniecText, window, -30.f);
                wysrodkuj(podpowiedzText, window, 40.f);

                currentState = AppState::GameOver;
            }
        }

        if (currentState == AppState::Exiting)
            window.close();

        // Render
        window.clear();

        if (currentState == AppState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == AppState::Playing)
        {
            game.render(window);
        }
        else if (currentState == AppState::GameOver)
        {
            game.render(window); // ostatnia klatka rozgrywki w tle
            window.draw(przyciemnienie);
            window.draw(koniecText);
            window.draw(podpowiedzText);
        }

        window.display();
    }

    return 0;
}
