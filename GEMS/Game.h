#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include <string>

#include "Board.h"
#include "Position.h"
#include "Animations.h"

enum class GameState
{
    WaitingForInput,
    SwappingForward,
    SwappingBack,
    RemovingMatches,
    FallingCells,
    GameOver
};

class Game
{
public:
    Game();

    void run();

private:
    sf::RenderWindow window;
    Board board;

    sf::Font font;
    bool fontLoaded;

    sf::FloatRect restartButtonBounds;

    std::optional<Position> selectedCell;
    std::vector<Position> currentMatches;

    GameState gameState;

    Position swapFirst;
    Position swapSecond;
    sf::Clock swapClock;

    sf::Clock removeClock;

    std::vector<FallMove> fallMoves;
    sf::Clock fallClock;

    std::string lastActionMessage;
    sf::Clock messageClock;

    int score;
    int movesLeft;

private:
    void handleEvents();
    void update();
    void render();

    void handleMouseClick(sf::Vector2i mousePosition);

    void addScoreForMatches(const std::vector<Position>& matches);
    void updateWindowTitle();

    void restartGame();

    void drawInterface();
    void drawSelectedCell();
    void drawMatchedCells();

    void showMessage(const std::string& message);

    void startSwapAnimation(Position first, Position second);
    void updateSwapAnimation();
    void finishSwapForward();
    void finishSwapBack();

    void drawSwapAnimation();

    sf::Vector2f getCellTopLeft(Position position) const;

    void startRemoveAnimation();
    void updateRemoveAnimation();
    void finishRemoveAnimation();
    void finishBoardProcessing();

    void drawRemoveAnimation();

    void startFallAnimation(const std::vector<FallMove>& moves);
    void updateFallAnimation();
    void finishFallAnimation();
    void drawFallAnimation();
};