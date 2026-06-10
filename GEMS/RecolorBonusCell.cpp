#include "RecolorBonusCell.h"

#include "Board.h"

RecolorBonusCell::RecolorBonusCell(int color)
    : BonusCell(color)
{
}

std::unique_ptr<Cell> RecolorBonusCell::clone() const
{
    return std::make_unique<RecolorBonusCell>(*this);
}

bool RecolorBonusCell::activate(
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

    board.applyRecolorBonus(target, getColor());
    return true;
}

void RecolorBonusCell::drawBonusMarker(
    sf::RenderWindow& window,
    sf::Vector2f topLeft,
    float scale
) const
{
    drawRoundMarker(window, topLeft, scale, sf::Color::Cyan);
}
