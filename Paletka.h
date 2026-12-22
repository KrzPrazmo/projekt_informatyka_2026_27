#pragma once
#include <SFML/Graphics.hpp>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    sf::RectangleShape shape;

public:
    Paletka(float _x, float _y, float _szer, float _wys, float _pred) {
        x = _x;
        y = _y;
        szerokosc = _szer;
        wysokosc = _wys;
        predkosc = _pred;

        shape.setSize({szerokosc, wysokosc});
        shape.setOrigin({szerokosc / 2, wysokosc / 2});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    // k = mnożnik czasu (1.0 = jedna klatka przy 60 FPS)
    void moveLeft(float k = 1.f) {
        x -= predkosc * k;
        shape.setPosition({x, y});
    }

    void moveRight(float k = 1.f) {
        x += predkosc * k;
        shape.setPosition({x, y});
    }

    void clampToBounds(float width) {
        if (x - szerokosc / 2 < 0) {
            x = szerokosc / 2;
        }
        if (x + szerokosc / 2 > width) {
            x = width - szerokosc / 2;
        }
        shape.setPosition({x, y});
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    void setPosition(sf::Vector2f pos) {
        x = pos.x;
        y = pos.y;
        shape.setPosition({x, y});
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
};
