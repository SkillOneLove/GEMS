#pragma once

#include "Cell.h"

class BonusCell : public Cell
{
public:
    explicit BonusCell(int color = 0);

protected:
    void drawRoundMarker(
        sf::RenderWindow& window,
        sf::Vector2f topLeft,
        float scale,
        sf::Color fillColor
    ) const;
};
