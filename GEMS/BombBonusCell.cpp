#include "BombBonusCell.h"

#include "Board.h"

BombBonusCell::BombBonusCell(int color)
    : BonusCell(color)
{
}

std::unique_ptr<Cell> BombBonusCell::clone() const
{
    return std::make_unique<BombBonusCell>(*this);
}

bool BombBonusCell::activate(
    Board& board,
    Position source,
    const std::vector<Position>& destroyedCells
)
{
    Position target = board.getRandomBonusTarget(source, destroyedCells);

    if (!board.isInside(target))
    {
        return false;
    }

    board.applyBombBonus(target, destroyedCells);
    return true;
}

void BombBonusCell::drawBonusMarker(
    sf::RenderWindow& window,
    sf::Vector2f topLeft,
    float scale
) const
{
    drawRoundMarker(window, topLeft, scale, sf::Color::Black);
}
