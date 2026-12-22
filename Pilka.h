#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include <algorithm>
#include "Paletka.h"
#include "Stone.h"

class Pilka {
private:
    float x, y;
    float vx, vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float _x, float _y, float _vx, float _vy, float _r) {
        x = _x;
        y = _y;
        vx = _vx;
        vy = _vy;
        radius = _r;

        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    // k = mnożnik czasu (1.0 = jedna klatka przy 60 FPS)
    void move(float k = 1.f) {
        x += vx * k;
        y += vy * k;
        shape.setPosition({x, y});
    }

    // Ustawia pozycje i predkosc (uzywane przy wczytywaniu zapisu)
    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }

    void bounceX() { vx = -vx; }
    void bounceY() { vy = -vy; }

    void collideWalls(float width, float height) {
        if (x - radius <= 0 || x + radius >= width) {
            bounceX();
            if (x - radius <= 0) x = radius;
            if (x + radius >= width) x = width - radius;
        }

        if (y - radius <= 0) {
            bounceY();
            y = radius;
        }
    }

    bool collidePaddle(const Paletka& p) {
        bool inXBounds = (x >= p.getX() - p.getSzerokosc() / 2) &&
                         (x <= p.getX() + p.getSzerokosc() / 2);

        bool inYBounds = (y + radius >= p.getY() - p.getWysokosc() / 2) &&
                         (y + radius <= p.getY() + p.getWysokosc() / 2);

        if (inXBounds && inYBounds) {
            vy = -std::abs(vy);
            y = p.getY() - p.getWysokosc() / 2 - radius;
            shape.setPosition({x, y});
            return true;
        }
        return false;
    }

    bool collideStone(Stone& s) {
        if (s.isDestroyed()) return false;

        sf::FloatRect bounds = s.getGlobalBounds();
        float left = bounds.position.x;
        float top = bounds.position.y;
        float right = left + bounds.size.x;
        float bottom = top + bounds.size.y;

        // Najbliższy punkt na prostokącie względem środka piłki
        float closestX = std::clamp(x, left, right);
        float closestY = std::clamp(y, top, bottom);

        float dx = x - closestX;
        float dy = y - closestY;

        if ((dx * dx + dy * dy) <= (radius * radius)) {
            s.trafienie();

            // Określenie kierunku odbicia (pionowo vs poziomo)
            if (std::abs(dx) > std::abs(dy)) {
                bounceX();
            } else {
                bounceY();
            }
            return true;
        }
        return false;
    }

    void draw(sf::RenderTarget& target) {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};
