#include "Board.h"

#include <algorithm>
#include <cmath>

#include "Constants.h"

Board::Board()
    : cells(Constants::Rows, std::vector<Cell>(Constants::Cols)),
    randomGenerator(std::random_device{}())
{
    generatePlayable();
}

void Board::generate()
{
    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            cells[row][col].color = 0;
            cells[row][col].empty = true;
        }
    }

    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            Position position{ row, col };

            cells[row][col].color = getSafeRandomColor(position);
            cells[row][col].empty = false;
        }
    }
}

int Board::getSafeRandomColor(Position position)
{
    std::vector<int> colors;

    for (int color = 0; color < Constants::ColorsCount; color++)
    {
        colors.push_back(color);
    }

    std::shuffle(colors.begin(), colors.end(), randomGenerator);

    for (int color : colors)
    {
        if (!wouldCreateMatch(position, color))
        {
            return color;
        }
    }

    return colors.front();
}

void Board::generatePlayable()
{
    for (int attempt = 0; attempt < Constants::MaxPlayableGenerationAttempts; attempt++)
    {
        generate();

        if (findMatches().empty() && hasPossibleMove())
        {
            return;
        }
    }
    generate();
}

bool Board::hasPossibleMove()
{
    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            Position current{ row, col };

            Position right{ row, col + 1 };
            Position down{ row + 1, col };

            if (canSwapCreateMatch(current, right))
            {
                return true;
            }

            if (canSwapCreateMatch(current, down))
            {
                return true;
            }
        }
    }

    return false;
}

void Board::shuffleUntilPlayable()
{
    std::vector<int> colors;

    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            if (!cells[row][col].empty)
            {
                colors.push_back(cells[row][col].color);
            }
        }
    }

    if (colors.empty())
    {
        generatePlayable();
        return;
    }

    for (int attempt = 0; attempt < Constants::MaxPlayableGenerationAttempts; attempt++)
    {
        std::shuffle(colors.begin(), colors.end(), randomGenerator);

        int index = 0;

        for (int row = 0; row < Constants::Rows; row++)
        {
            for (int col = 0; col < Constants::Cols; col++)
            {
                cells[row][col].color = colors[index];
                cells[row][col].empty = false;
                index++;
            }
        }

        if (findMatches().empty() && hasPossibleMove())
        {
            return;
        }
    }

    generatePlayable();
}

bool Board::canSwapCreateMatch(Position first, Position second)
{
    if (!isInside(first) || !isInside(second))
    {
        return false;
    }

    if (!areNeighbors(first, second))
    {
        return false;
    }

    if (areSameColor(first, second))
    {
        return false;
    }

    swapCells(first, second);

    bool result = hasMatchAt(first) || hasMatchAt(second);

    swapCells(first, second);

    return result;
}

void Board::draw(sf::RenderWindow& window) const
{
    std::vector<Position> hiddenCells;
    draw(window, hiddenCells);
}

void Board::draw(sf::RenderWindow& window, const std::vector<Position>& hiddenCells) const
{
    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            Position current{ row, col };

            float x = static_cast<float>(col * Constants::CellSize);
            float y = static_cast<float>(
                Constants::TopPanelHeight + row * Constants::CellSize
                );

            sf::RectangleShape cellBackground;

            cellBackground.setSize({
                static_cast<float>(Constants::CellSize - 2),
                static_cast<float>(Constants::CellSize - 2)
                });

            cellBackground.setPosition({ x, y });
            cellBackground.setFillColor(sf::Color(35, 35, 35));
            cellBackground.setOutlineColor(sf::Color(15, 15, 15));
            cellBackground.setOutlineThickness(1.f);

            window.draw(cellBackground);

            if (cells[row][col].empty)
            {
                continue;
            }

            bool hidden = false;

            for (Position hiddenCell : hiddenCells)
            {
                if (hiddenCell == current)
                {
                    hidden = true;
                    break;
                }
            }

            if (hidden)
            {
                continue;
            }

            drawGemAt(window, current, { x, y });
        }
    }
}

void Board::drawGemAt(
    sf::RenderWindow& window,
    Position position,
    sf::Vector2f topLeft
) const
{
    drawGemAt(window, position, topLeft, 1.f);
}

void Board::drawGemAt(
    sf::RenderWindow& window,
    Position position,
    sf::Vector2f topLeft,
    float scale
) const
{
    if (!isInside(position))
    {
        return;
    }

    if (cells[position.row][position.col].empty)
    {
        return;
    }

    drawGemColorAt(
        window,
        cells[position.row][position.col].color,
        topLeft,
        scale
    );
}

void Board::drawGemColorAt(
    sf::RenderWindow& window,
    int color,
    sf::Vector2f topLeft,
    float scale
) const
{
    if (scale <= 0.02f)
    {
        return;
    }

    float scaledCellSize = Constants::CellSize * scale;
    float offset = (Constants::CellSize - scaledCellSize) / 2.f;

    float x = topLeft.x + offset;
    float y = topLeft.y + offset;

    sf::ConvexShape gem;
    gem.setPointCount(5);

    float padding = 10.f * scale;

    float left = x + padding;
    float right = x + scaledCellSize - padding;
    float top = y + padding;
    float bottom = y + scaledCellSize - padding;

    float centerX = x + scaledCellSize / 2.f;

    gem.setPoint(0, { centerX, top });
    gem.setPoint(1, { right, y + scaledCellSize * 0.40f });
    gem.setPoint(2, { x + scaledCellSize * 0.75f, bottom });
    gem.setPoint(3, { x + scaledCellSize * 0.25f, bottom });
    gem.setPoint(4, { left, y + scaledCellSize * 0.40f });

    gem.setFillColor(getSfColor(color));
    gem.setOutlineColor(sf::Color::White);
    gem.setOutlineThickness(2.f * scale);

    window.draw(gem);

    sf::CircleShape shine;
    shine.setRadius(6.f * scale);
    shine.setPosition({ x + 18.f * scale, y + 14.f * scale });
    shine.setFillColor(sf::Color(255, 255, 255, 120));

    window.draw(shine);
}

bool Board::isInside(Position position) const
{
    return position.row >= 0 &&
        position.row < Constants::Rows &&
        position.col >= 0 &&
        position.col < Constants::Cols;
}

bool Board::areNeighbors(Position first, Position second) const
{
    int rowDifference = std::abs(first.row - second.row);
    int colDifference = std::abs(first.col - second.col);

    return rowDifference + colDifference == 1;
}

void Board::swapCells(Position first, Position second)
{
    if (!isInside(first) || !isInside(second))
    {
        return;
    }

    std::swap(cells[first.row][first.col], cells[second.row][second.col]);
}

Position Board::pixelToPosition(sf::Vector2i pixel) const
{
    if (pixel.x < 0 || pixel.y < Constants::TopPanelHeight)
    {
        return Position{ -1, -1 };
    }

    int col = pixel.x / Constants::CellSize;
    int row = (pixel.y - Constants::TopPanelHeight) / Constants::CellSize;

    return Position{ row, col };
}

int Board::getRandomColor()
{
    std::uniform_int_distribution<int> distribution(0, Constants::ColorsCount - 1);
    return distribution(randomGenerator);
}

sf::Color Board::getSfColor(int color) const
{
    switch (color)
    {
    case 0:
        return sf::Color::Red;
    case 1:
        return sf::Color::Green;
    case 2:
        return sf::Color::Blue;
    case 3:
        return sf::Color::Yellow;
    case 4:
        return sf::Color::Magenta;
    default:
        return sf::Color::White;
    }
}

std::vector<Position> Board::findMatches() const
{
    std::vector<Position> matches;

    std::vector<std::vector<bool>> visited(
        Constants::Rows,
        std::vector<bool>(Constants::Cols, false)
    );

    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            Position current{ row, col };

            if (visited[row][col])
            {
                continue;
            }

            if (cells[row][col].empty)
            {
                visited[row][col] = true;
                continue;
            }

            std::vector<Position> group = collectSameColorGroup(current, visited);

            if (group.size() >= 3)
            {
                matches.insert(matches.end(), group.begin(), group.end());
            }
        }
    }

    return matches;
}

bool Board::hasMatchAt(Position position) const
{
    if (!isInside(position))
    {
        return false;
    }

    if (cells[position.row][position.col].empty)
    {
        return false;
    }

    std::vector<std::vector<bool>> visited(
        Constants::Rows,
        std::vector<bool>(Constants::Cols, false)
    );

    std::vector<Position> group = collectSameColorGroup(position, visited);

    return group.size() >= 3;
}

std::vector<Position> Board::collectSameColorGroup(
    Position start,
    std::vector<std::vector<bool>>& visited
) const
{
    std::vector<Position> group;

    if (!isInside(start))
    {
        return group;
    }

    if (cells[start.row][start.col].empty)
    {
        return group;
    }

    int targetColor = cells[start.row][start.col].color;

    std::vector<Position> stack;
    stack.push_back(start);

    visited[start.row][start.col] = true;

    const int rowDirections[4] = { -1, 1, 0, 0 };
    const int colDirections[4] = { 0, 0, -1, 1 };

    while (!stack.empty())
    {
        Position current = stack.back();
        stack.pop_back();

        group.push_back(current);

        for (int i = 0; i < 4; i++)
        {
            Position next{
                current.row + rowDirections[i],
                current.col + colDirections[i]
            };

            if (!isInside(next))
            {
                continue;
            }

            if (visited[next.row][next.col])
            {
                continue;
            }

            if (cells[next.row][next.col].empty)
            {
                continue;
            }

            if (cells[next.row][next.col].color != targetColor)
            {
                continue;
            }

            visited[next.row][next.col] = true;
            stack.push_back(next);
        }
    }

    return group;
}

bool Board::areSameColor(Position first, Position second) const
{
    if (!isInside(first) || !isInside(second))
    {
        return false;
    }

    if (cells[first.row][first.col].empty || cells[second.row][second.col].empty)
    {
        return false;
    }

    return cells[first.row][first.col].color == cells[second.row][second.col].color;
}

void Board::removeCells(const std::vector<Position>& positions)
{
    for (Position position : positions)
    {
        if (!isInside(position))
        {
            continue;
        }

        cells[position.row][position.col].empty = true;
    }
}

std::vector<FallMove> Board::applyGravityWithAnimation()
{
    std::vector<FallMove> moves;

    std::vector<std::vector<Cell>> newCells(
        Constants::Rows,
        std::vector<Cell>(Constants::Cols)
    );

    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            newCells[row][col].empty = true;
            newCells[row][col].color = 0;
        }
    }

    std::vector<int> newCellsCountByColumn(Constants::Cols, 0);

    for (int col = 0; col < Constants::Cols; col++)
    {
        int writeRow = Constants::Rows - 1;

        for (int row = Constants::Rows - 1; row >= 0; row--)
        {
            if (!cells[row][col].empty)
            {
                newCells[writeRow][col] = cells[row][col];
                newCells[writeRow][col].empty = false;

                if (writeRow != row)
                {
                    moves.push_back(
                        FallMove{
                            Position{ row, col },
                            Position{ writeRow, col },
                            cells[row][col].color,
                            false
                        }
                    );
                }

                writeRow--;
            }
        }

        newCellsCountByColumn[col] = writeRow + 1;
    }

    cells = newCells;

    for (int col = 0; col < Constants::Cols; col++)
    {
        int newCellsCount = newCellsCountByColumn[col];

        for (int row = 0; row < newCellsCount; row++)
        {
            Position to{ row, col };

            int color = getSafeRandomColor(to);

            cells[row][col].color = color;
            cells[row][col].empty = false;

            Position from{ row - newCellsCount, col };

            moves.push_back(
                FallMove{
                    from,
                    to,
                    color,
                    true
                }
            );
        }
    }

    return moves;
}

void Board::applyGravity()
{
    for (int col = 0; col < Constants::Cols; col++)
    {
        int writeRow = Constants::Rows - 1;

        for (int row = Constants::Rows - 1; row >= 0; row--)
        {
            if (!cells[row][col].empty)
            {
                if (writeRow != row)
                {
                    cells[writeRow][col] = cells[row][col];
                }

                writeRow--;
            }
        }

        for (int row = writeRow; row >= 0; row--)
        {
            cells[row][col].color = 0;
            cells[row][col].empty = true;
        }
    }

    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            if (cells[row][col].empty)
            {
                Position position{ row, col };

                cells[row][col].color = getSafeRandomColor(position);
                cells[row][col].empty = false;
            }
        }
    }
}

bool Board::wouldCreateMatch(Position position, int color) const
{
    if (!isInside(position))
    {
        return true;
    }

    std::vector<std::vector<bool>> visited(
        Constants::Rows,
        std::vector<bool>(Constants::Cols, false)
    );

    std::vector<Position> stack;
    stack.push_back(position);

    visited[position.row][position.col] = true;

    int connectedCount = 0;

    const int rowDirections[4] = { -1, 1, 0, 0 };
    const int colDirections[4] = { 0, 0, -1, 1 };

    while (!stack.empty())
    {
        Position current = stack.back();
        stack.pop_back();

        connectedCount++;

        if (connectedCount >= 3)
        {
            return true;
        }

        for (int i = 0; i < 4; i++)
        {
            Position next{
                current.row + rowDirections[i],
                current.col + colDirections[i]
            };

            if (!isInside(next))
            {
                continue;
            }

            if (visited[next.row][next.col])
            {
                continue;
            }

            if (cells[next.row][next.col].empty)
            {
                continue;
            }

            if (cells[next.row][next.col].color != color)
            {
                continue;
            }

            visited[next.row][next.col] = true;
            stack.push_back(next);
        }
    }

    return false;
}

int Board::applyBonusesFromDestroyedCells(const std::vector<Position>& destroyedCells)
{
    int activatedBonuses = 0;

    for (Position source : destroyedCells)
    {
        if (!isInside(source))
        {
            continue;
        }

        if (cells[source.row][source.col].empty)
        {
            continue;
        }

        if (!shouldDropBonus())
        {
            continue;
        }

        int sourceColor = cells[source.row][source.col].color;

        Position target = getRandomBonusTarget(source, destroyedCells);

        if (!isInside(target))
        {
            continue;
        }

        std::uniform_int_distribution<int> bonusTypeDistribution(0, 1);
        int bonusType = bonusTypeDistribution(randomGenerator);

        if (bonusType == 0)
        {
            applyRecolorBonus(target, sourceColor);
        }
        else
        {
            applyBombBonus(target, destroyedCells);
        }

        activatedBonuses++;
    }

    return activatedBonuses;
}

bool Board::shouldDropBonus()
{
    std::uniform_int_distribution<int> distribution(1, 100);

    return distribution(randomGenerator) <= Constants::BonusDropChancePercent;
}

Position Board::getRandomBonusTarget(
    Position source,
    const std::vector<Position>& forbiddenPositions
)
{
    std::vector<Position> candidates = getPositionsInRadius(
        source,
        Constants::BonusRadius
    );

    std::vector<Position> validCandidates;

    for (Position candidate : candidates)
    {
        if (!isInside(candidate))
        {
            continue;
        }

        if (candidate == source)
        {
            continue;
        }

        if (containsPosition(forbiddenPositions, candidate))
        {
            continue;
        }

        if (cells[candidate.row][candidate.col].empty)
        {
            continue;
        }

        validCandidates.push_back(candidate);
    }

    if (validCandidates.empty())
    {
        return Position{ -1, -1 };
    }

    std::shuffle(
        validCandidates.begin(),
        validCandidates.end(),
        randomGenerator
    );

    return validCandidates.front();
}

void Board::applyRecolorBonus(Position target, int sourceColor)
{
    if (!isInside(target))
    {
        return;
    }

    if (cells[target.row][target.col].empty)
    {
        return;
    }

    cells[target.row][target.col].color = sourceColor;

    std::vector<Position> candidates = getPositionsInRadius(
        target,
        Constants::BonusRadius
    );

    std::vector<Position> validCandidates;

    for (Position candidate : candidates)
    {
        if (!isInside(candidate))
        {
            continue;
        }

        if (candidate == target)
        {
            continue;
        }

        if (areNeighbors(target, candidate))
        {
            continue;
        }

        if (cells[candidate.row][candidate.col].empty)
        {
            continue;
        }

        validCandidates.push_back(candidate);
    }

    std::shuffle(
        validCandidates.begin(),
        validCandidates.end(),
        randomGenerator
    );

    int recolorCount = std::min(
        Constants::RecolorExtraCellsCount,
        static_cast<int>(validCandidates.size())
    );

    for (int i = 0; i < recolorCount; i++)
    {
        Position position = validCandidates[i];
        cells[position.row][position.col].color = sourceColor;
    }
}

void Board::applyBombBonus(
    Position target,
    const std::vector<Position>& forbiddenPositions
)
{
    if (!isInside(target))
    {
        return;
    }

    if (cells[target.row][target.col].empty)
    {
        return;
    }

    cells[target.row][target.col].empty = true;

    std::vector<Position> candidates;

    for (int row = 0; row < Constants::Rows; row++)
    {
        for (int col = 0; col < Constants::Cols; col++)
        {
            Position current{ row, col };

            if (current == target)
            {
                continue;
            }

            if (containsPosition(forbiddenPositions, current))
            {
                continue;
            }

            if (cells[row][col].empty)
            {
                continue;
            }

            candidates.push_back(current);
        }
    }

    std::shuffle(
        candidates.begin(),
        candidates.end(),
        randomGenerator
    );

    int extraDestroyCount = std::min(
        Constants::BombCellsCount - 1,
        static_cast<int>(candidates.size())
    );

    for (int i = 0; i < extraDestroyCount; i++)
    {
        Position position = candidates[i];
        cells[position.row][position.col].empty = true;
    }
}

std::vector<Position> Board::getPositionsInRadius(Position center, int radius) const
{
    std::vector<Position> positions;

    for (int row = center.row - radius; row <= center.row + radius; row++)
    {
        for (int col = center.col - radius; col <= center.col + radius; col++)
        {
            Position position{ row, col };

            if (isInside(position))
            {
                positions.push_back(position);
            }
        }
    }

    return positions;
}

bool Board::containsPosition(const std::vector<Position>& positions,Position position) const
{
    for (Position current : positions)
    {
        if (current == position)
        {
            return true;
        }
    }

    return false;
}