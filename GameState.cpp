#include "GameState.h"
#include <fstream>
#include <iomanip>
#include <limits>

void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones)
{
    paddlePosition = sf::Vector2f(p.getX(), p.getY());
    ballPosition = sf::Vector2f(b.getX(), b.getY());
    ballVelocity = sf::Vector2f(b.getVx(), b.getVy());

    blocks.clear();
    blocks.reserve(stones.size());
    for (const auto& s : stones)
    {
        const sf::Vector2f pos = s.getPosition();
        blocks.push_back({pos.x, pos.y, s.getHP()});
    }
}

bool GameState::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
        return false;

    // Pelna precyzja floata, zeby po wczytaniu pozycje byly identyczne
    file << std::setprecision(std::numeric_limits<float>::max_digits10);

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";

    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";

    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks)
    {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return !file.fail();
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false;

    std::string label;
    sf::Vector2f paddle;
    sf::Vector2f ballPos;
    sf::Vector2f ballVel;
    int blocksCount = 0;

    // Dane trafiaja do pol dopiero, gdy caly plik jest poprawny
    if (!(file >> label >> paddle.x >> paddle.y) || label != "PADDLE")
        return false;

    if (!(file >> label >> ballPos.x >> ballPos.y >> ballVel.x >> ballVel.y) || label != "BALL")
        return false;

    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" ||
        blocksCount < 0 || blocksCount > 10000)
        return false;

    std::vector<BlockData> loaded;
    loaded.reserve(blocksCount);
    for (int i = 0; i < blocksCount; ++i)
    {
        BlockData data;
        if (!(file >> data.x >> data.y >> data.hp) || data.hp <= 0)
            return false;
        loaded.push_back(data);
    }

    paddlePosition = paddle;
    ballPosition = ballPos;
    ballVelocity = ballVel;
    blocks = std::move(loaded);
    return true;
}

void GameState::apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f blockSize) const
{
    p.setPosition(paddlePosition);
    b.reset(ballPosition, ballVelocity);

    stones.clear();
    for (const auto& data : blocks)
    {
        stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
    }
}
