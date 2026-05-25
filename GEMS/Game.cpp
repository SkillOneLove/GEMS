#include "Game.h"

#include "Constants.h"

Game::Game()
    : window(
        sf::VideoMode({
            static_cast<unsigned int>(Constants::WindowWidth),
            static_cast<unsigned int>(Constants::WindowHeight)
            }),
        "GEMS"
    ),
    gameState(GameState::WaitingForInput),
    score(0),
    movesLeft(Constants::StartMoves),
    fontLoaded(false)
{
    window.setFramerateLimit(60);

    fontLoaded = font.openFromFile("assets/fonts/cuyabra-Regular.ttf");

    restartButtonBounds = sf::FloatRect(
        { static_cast<float>(Constants::WindowWidth - 170), 20.f },
        { 150.f, 40.f }
    );

    updateWindowTitle();
}

void Game::run()
{
    while (window.isOpen())
    {
        handleEvents();
        update();
        render();
    }
}

void Game::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::R)
            {
                restartGame();
            }
        }

        if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (mouseButton->button == sf::Mouse::Button::Left)
            {
                handleMouseClick(mouseButton->position);
            }
        }
    }
}

void Game::update()
{
    if (gameState == GameState::SwappingForward ||
        gameState == GameState::SwappingBack)
    {
        updateSwapAnimation();
        return;
    }

    if (gameState == GameState::RemovingMatches)
    {
        updateRemoveAnimation();
        return;
    }

    if (gameState == GameState::FallingCells)
    {
        updateFallAnimation();
        return;
    }
}
void Game::render()
{
    window.clear(sf::Color::Black);

    drawInterface();

    if (gameState == GameState::SwappingForward ||
        gameState == GameState::SwappingBack)
    {
        board.draw(window, { swapFirst, swapSecond });
    }
    else if (gameState == GameState::RemovingMatches)
    {
        board.draw(window, currentMatches);
    }
    else if (gameState == GameState::FallingCells)
    {
        std::vector<Position> hiddenCells;

        for (const FallMove& move : fallMoves)
        {
            hiddenCells.push_back(move.to);
        }

        board.draw(window, hiddenCells);
    }
    else
    {
        board.draw(window);
    }

    if (gameState != GameState::RemovingMatches &&
        gameState != GameState::FallingCells)
    {
        drawMatchedCells();
    }

    drawSelectedCell();
    drawSwapAnimation();
    drawRemoveAnimation();
    drawFallAnimation();

    window.display();
}

void Game::handleMouseClick(sf::Vector2i mousePosition)
{
    sf::Vector2f mouseFloatPosition(
        static_cast<float>(mousePosition.x),
        static_cast<float>(mousePosition.y)
    );

    if (restartButtonBounds.contains(mouseFloatPosition))
    {
        restartGame();
        return;
    }

    if (gameState != GameState::WaitingForInput)
    {
        return;
    }

    if (movesLeft <= 0)
    {
        gameState = GameState::GameOver;
        selectedCell.reset();
        updateWindowTitle();
        return;
    }

    Position clickedCell = board.pixelToPosition(mousePosition);

    if (!board.isInside(clickedCell))
    {
        return;
    }

    currentMatches.clear();

    if (!selectedCell.has_value())
    {
        selectedCell = clickedCell;
        return;
    }

    if (selectedCell.value() == clickedCell)
    {
        selectedCell.reset();
        return;
    }

    if (!board.areNeighbors(selectedCell.value(), clickedCell))
    {
        selectedCell = clickedCell;
        return;
    }

    Position first = selectedCell.value();
    Position second = clickedCell;

    if (board.areSameColor(first, second))
    {
        selectedCell.reset();
        return;
    }

    startSwapAnimation(first, second);
    selectedCell.reset();
}

void Game::drawSelectedCell()
{
    if (!selectedCell.has_value())
    {
        return;
    }

    sf::RectangleShape outline;

    outline.setSize({
        static_cast<float>(Constants::CellSize - 4),
        static_cast<float>(Constants::CellSize - 4)
        });

    outline.setPosition({
        static_cast<float>(selectedCell->col * Constants::CellSize + 2),
        static_cast<float>(Constants::TopPanelHeight + selectedCell->row * Constants::CellSize + 2)
        });

    outline.setFillColor(sf::Color::Transparent);
    outline.setOutlineColor(sf::Color::White);
    outline.setOutlineThickness(4.f);

    window.draw(outline);
}

void Game::drawMatchedCells()
{
    for (Position position : currentMatches)
    {
        sf::RectangleShape outline;

        outline.setSize({
            static_cast<float>(Constants::CellSize - 8),
            static_cast<float>(Constants::CellSize - 8)
            });

        outline.setPosition({
            static_cast<float>(position.col * Constants::CellSize + 4),
            static_cast<float>(Constants::TopPanelHeight + position.row * Constants::CellSize + 4)
            });

        outline.setFillColor(sf::Color::Transparent);
        outline.setOutlineColor(sf::Color::Cyan);
        outline.setOutlineThickness(4.f);

        window.draw(outline);
    }
}

void Game::addScoreForMatches(const std::vector<Position>& matches)
{
    score += static_cast<int>(matches.size()) * Constants::ScorePerCell;
}

void Game::updateWindowTitle()
{
    if (gameState == GameState::GameOver)
    {
        window.setTitle(
            "GEMS | Game Over | Score: " +
            std::to_string(score)
        );

        return;
    }

    window.setTitle(
        "GEMS | Score: " +
        std::to_string(score) +
        " | Moves: " +
        std::to_string(movesLeft)
    );
}

void Game::restartGame()
{
    board.generatePlayable();

    selectedCell.reset();
    currentMatches.clear();
    lastActionMessage.clear();

    score = 0;
    movesLeft = Constants::StartMoves;

    gameState = GameState::WaitingForInput;

    updateWindowTitle();
}

void Game::drawInterface()
{
    sf::RectangleShape panel;
    panel.setSize({
        static_cast<float>(Constants::WindowWidth),
        static_cast<float>(Constants::TopPanelHeight)
        });
    panel.setPosition({ 0.f, 0.f });
    panel.setFillColor(sf::Color(25, 25, 25));

    window.draw(panel);

    sf::RectangleShape restartButton;
    restartButton.setPosition(restartButtonBounds.position);
    restartButton.setSize(restartButtonBounds.size);
    restartButton.setFillColor(sf::Color(70, 70, 70));
    restartButton.setOutlineColor(sf::Color::White);
    restartButton.setOutlineThickness(2.f);

    window.draw(restartButton);

    if (!fontLoaded)
    {
        return;
    }

    sf::Text infoText(
        font,
        "Score: " + std::to_string(score) +
        "    Moves: " + std::to_string(movesLeft),
        26
    );

    infoText.setPosition({ 20.f, 20.f });
    infoText.setFillColor(sf::Color::White);

    window.draw(infoText);

    sf::Text restartText(
        font,
        "Restart",
        22
    );

    restartText.setPosition({
        restartButtonBounds.position.x + 30.f,
        restartButtonBounds.position.y + 7.f
        });

    restartText.setFillColor(sf::Color::White);

    window.draw(restartText);

    if (gameState == GameState::GameOver)
    {
        sf::Text gameOverText(
            font,
            "GAME OVER",
            24
        );

        gameOverText.setPosition({ 220.f, 50.f });
        gameOverText.setFillColor(sf::Color::Red);

        window.draw(gameOverText);
    }
    else if (!lastActionMessage.empty() &&
        messageClock.getElapsedTime().asSeconds() < Constants::MessageDisplaySeconds)
    {
        sf::Text messageText(
            font,
            lastActionMessage,
            24
        );

        messageText.setPosition({ 220.f, 50.f });
        messageText.setFillColor(sf::Color::Yellow);

        window.draw(messageText);
    }
}

void Game::showMessage(const std::string& message)
{
    lastActionMessage = message;
    messageClock.restart();
}

void Game::startSwapAnimation(Position first, Position second)
{
    swapFirst = first;
    swapSecond = second;

    gameState = GameState::SwappingForward;
    swapClock.restart();
}

void Game::updateSwapAnimation()
{
    if (swapClock.getElapsedTime().asSeconds() < Constants::SwapAnimationSeconds)
    {
        return;
    }

    if (gameState == GameState::SwappingForward)
    {
        finishSwapForward();
        return;
    }

    if (gameState == GameState::SwappingBack)
    {
        finishSwapBack();
        return;
    }
}

void Game::finishSwapForward()
{
    board.swapCells(swapFirst, swapSecond);

    bool hasMatch =
        board.hasMatchAt(swapFirst) ||
        board.hasMatchAt(swapSecond);

    if (hasMatch)
    {
        currentMatches = board.findMatches();

        movesLeft--;

        updateWindowTitle();

        startRemoveAnimation();
    }
    else
    {
        board.swapCells(swapFirst, swapSecond);

        gameState = GameState::SwappingBack;
        swapClock.restart();
    }
}

void Game::finishSwapBack()
{
    gameState = GameState::WaitingForInput;
}

sf::Vector2f Game::getCellTopLeft(Position position) const
{
    return {
        static_cast<float>(position.col * Constants::CellSize),
        static_cast<float>(
            Constants::TopPanelHeight + position.row * Constants::CellSize
        )
    };
}

void Game::drawSwapAnimation()
{
    if (gameState != GameState::SwappingForward &&
        gameState != GameState::SwappingBack)
    {
        return;
    }

    float progress =
        swapClock.getElapsedTime().asSeconds() / Constants::SwapAnimationSeconds;

    if (progress > 1.f)
    {
        progress = 1.f;
    }

    if (progress < 0.f)
    {
        progress = 0.f;
    }

    if (gameState == GameState::SwappingBack)
    {
        progress = 1.f - progress;
    }

    sf::Vector2f firstStart = getCellTopLeft(swapFirst);
    sf::Vector2f secondStart = getCellTopLeft(swapSecond);

    sf::Vector2f firstPosition{
        firstStart.x + (secondStart.x - firstStart.x) * progress,
        firstStart.y + (secondStart.y - firstStart.y) * progress
    };

    sf::Vector2f secondPosition{
        secondStart.x + (firstStart.x - secondStart.x) * progress,
        secondStart.y + (firstStart.y - secondStart.y) * progress
    };

    board.drawGemAt(window, swapFirst, firstPosition);
    board.drawGemAt(window, swapSecond, secondPosition);
}

void Game::startRemoveAnimation()
{
    if (currentMatches.empty())
    {
        finishBoardProcessing();
        return;
    }

    gameState = GameState::RemovingMatches;
    removeClock.restart();
}

void Game::updateRemoveAnimation()
{
    if (removeClock.getElapsedTime().asSeconds() < Constants::RemoveAnimationSeconds)
    {
        return;
    }

    finishRemoveAnimation();
}

void Game::finishRemoveAnimation()
{
    addScoreForMatches(currentMatches);

    int activatedBonuses = board.applyBonusesFromDestroyedCells(currentMatches);

    if (activatedBonuses > 0)
    {
        showMessage("Bonus x" + std::to_string(activatedBonuses) + "!");
    }

    board.removeCells(currentMatches);

    fallMoves = board.applyGravityWithAnimation();

    currentMatches.clear();

    updateWindowTitle();

    if (fallMoves.empty())
    {
        finishFallAnimation();
    }
    else
    {
        startFallAnimation(fallMoves);
    }
}

void Game::finishBoardProcessing()
{
    if (!board.hasPossibleMove())
    {
        board.shuffleUntilPlayable();
    }

    selectedCell.reset();

    if (movesLeft <= 0)
    {
        gameState = GameState::GameOver;
    }
    else
    {
        gameState = GameState::WaitingForInput;
    }

    updateWindowTitle();
}

void Game::drawRemoveAnimation()
{
    if (gameState != GameState::RemovingMatches)
    {
        return;
    }

    float progress =
        removeClock.getElapsedTime().asSeconds() / Constants::RemoveAnimationSeconds;

    if (progress > 1.f)
    {
        progress = 1.f;
    }

    if (progress < 0.f)
    {
        progress = 0.f;
    }

    float scale = 1.f - progress;

    for (Position position : currentMatches)
    {
        sf::Vector2f topLeft = getCellTopLeft(position);
        board.drawGemAt(window, position, topLeft, scale);
    }
}

void Game::startFallAnimation(const std::vector<FallMove>& moves)
{
    fallMoves = moves;
    gameState = GameState::FallingCells;
    fallClock.restart();
}

void Game::updateFallAnimation()
{
    if (fallClock.getElapsedTime().asSeconds() < Constants::FallAnimationSeconds)
    {
        return;
    }

    finishFallAnimation();
}

void Game::finishFallAnimation()
{
    fallMoves.clear();

    currentMatches = board.findMatches();

    if (currentMatches.empty())
    {
        finishBoardProcessing();
    }
    else
    {
        startRemoveAnimation();
    }
}

void Game::drawFallAnimation()
{
    if (gameState != GameState::FallingCells)
    {
        return;
    }

    float progress =
        fallClock.getElapsedTime().asSeconds() / Constants::FallAnimationSeconds;

    if (progress > 1.f)
    {
        progress = 1.f;
    }

    if (progress < 0.f)
    {
        progress = 0.f;
    }

    for (const FallMove& move : fallMoves)
    {
        sf::Vector2f start = getCellTopLeft(move.from);
        sf::Vector2f end = getCellTopLeft(move.to);

        sf::Vector2f current{
            start.x + (end.x - start.x) * progress,
            start.y + (end.y - start.y) * progress
        };

        board.drawGemColorAt(
            window,
            move.color,
            current,
            1.f
        );
    }
}