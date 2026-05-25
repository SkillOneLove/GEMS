#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <random>

#include "Cell.h"
#include "Position.h"
#include "Animations.h"

class Board
{
public:
    Board();

    void generate();
    void generatePlayable();

    void draw(sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window, const std::vector<Position>& hiddenCells) const;

    std::vector<FallMove> applyGravityWithAnimation();

    void drawGemAt(sf::RenderWindow& window, Position position,sf::Vector2f topLeft) const;
    void drawGemAt(sf::RenderWindow& window, Position position, sf::Vector2f topLeft, float scale) const;
    void drawGemColorAt(sf::RenderWindow& window, int color, sf::Vector2f topLeft, float scale = 1.f) const;

    bool isInside(Position position) const;
    bool areNeighbors(Position first, Position second) const;
    bool areSameColor(Position first, Position second) const;

    bool canSwapCreateMatch(Position first, Position second);
    bool hasPossibleMove();

    void swapCells(Position first, Position second);
    void removeCells(const std::vector<Position>& positions);
    void applyGravity();

    void shuffleUntilPlayable();

    int applyBonusesFromDestroyedCells(const std::vector<Position>& destroyedCells);

    Position pixelToPosition(sf::Vector2i pixel) const;

    std::vector<Position> findMatches() const;
    bool hasMatchAt(Position position) const;


private:
    std::vector<std::vector<Cell>> cells;
    std::mt19937 randomGenerator;

private:
    int getRandomColor();
    int getSafeRandomColor(Position position);

    sf::Color getSfColor(int color) const;

    bool wouldCreateMatch(Position position, int color) const;

    bool shouldDropBonus();
    Position getRandomBonusTarget(
        Position source,
        const std::vector<Position>& forbiddenPositions
    );

    void applyRecolorBonus(Position target, int sourceColor);
    void applyBombBonus(
        Position target,
        const std::vector<Position>& forbiddenPositions
    );

    std::vector<Position> getPositionsInRadius(Position center, int radius) const;
    bool containsPosition(const std::vector<Position>& positions, Position position) const;

    std::vector<Position> collectSameColorGroup(
        Position start,
        std::vector<std::vector<bool>>& visited
    ) const;
};