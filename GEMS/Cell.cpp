#include "Cell.h"

#include "Board.h"

Cell::Cell(int color)
    : color(color)
{
}

int Cell::getColor() const
{
    return color;
}

void Cell::setColor(int newColor)
{
    color = newColor;
}

bool Cell::activate(
    Board& board,
    Position source,
    const std::vector<Position>& destroyedCells
)
{
    (void)board;
    (void)source;
    (void)destroyedCells;

    return false;
}

void Cell::drawBonusMarker(
    sf::RenderWindow& window,
    sf::Vector2f topLeft,
    float scale
) const
{
    (void)window;
    (void)topLeft;
    (void)scale;
}
