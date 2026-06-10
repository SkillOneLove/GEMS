#pragma once

#include <memory>
#include <vector>

#include <SFML/Graphics.hpp>

#include "Position.h"

class Board;

class Cell
{
public:
    explicit Cell(int color = 0);
    virtual ~Cell() = default;

    int getColor() const;
    void setColor(int newColor);

    virtual std::unique_ptr<Cell> clone() const = 0;

    virtual bool activate(
        Board& board,
        Position source,
        const std::vector<Position>& destroyedCells
    );

    virtual void drawBonusMarker(
        sf::RenderWindow& window,
        sf::Vector2f topLeft,
        float scale
    ) const;

private:
    int color;
};
