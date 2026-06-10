#pragma once

#include "BonusCell.h"

class RecolorBonusCell final : public BonusCell
{
public:
    explicit RecolorBonusCell(int color = 0);

    std::unique_ptr<Cell> clone() const override;

    bool activate(
        Board& board,
        Position source,
        const std::vector<Position>& destroyedCells
    ) override;

    void drawBonusMarker(
        sf::RenderWindow& window,
        sf::Vector2f topLeft,
        float scale
    ) const override;
};
