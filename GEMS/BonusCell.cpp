#include "BonusCell.h"

#include "Constants.h"

BonusCell::BonusCell(int color)
    : Cell(color)
{
}

void BonusCell::drawRoundMarker(
    sf::RenderWindow& window,
    sf::Vector2f topLeft,
    float scale,
    sf::Color fillColor
) const
{
    float scaledCellSize = Constants::CellSize * scale;
    float offset = (Constants::CellSize - scaledCellSize) / 2.f;

    float x = topLeft.x + offset;
    float y = topLeft.y + offset;

    sf::CircleShape marker;
    marker.setRadius(8.f * scale);
    marker.setOrigin({ 8.f * scale, 8.f * scale });
    marker.setPosition({
        x + scaledCellSize / 2.f,
        y + scaledCellSize / 2.f
    });

    marker.setFillColor(fillColor);
    marker.setOutlineColor(sf::Color::White);
    marker.setOutlineThickness(2.f * scale);

    window.draw(marker);
}
