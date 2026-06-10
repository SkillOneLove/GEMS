#pragma once

namespace Constants
{
    inline constexpr int Rows = 8;
    inline constexpr int Cols = 8;

    inline constexpr int CellSize = 64;
    inline constexpr int TopPanelHeight = 80;

    inline constexpr int ColorsCount = 5;

    inline constexpr int WindowWidth = Cols * CellSize;
    inline constexpr int WindowHeight = Rows * CellSize + TopPanelHeight;

    inline constexpr float CascadeDelaySeconds = 0.25f;
    inline constexpr float SwapAnimationSeconds = 0.18f;
    inline constexpr float RemoveAnimationSeconds = 0.22f;
    inline constexpr float MessageDisplaySeconds = 1.2f;
    inline constexpr float FallAnimationSeconds = 0.25f;

    inline constexpr int MaxPlayableGenerationAttempts = 300;

    inline constexpr int BonusDropChancePercent = 10;
    inline constexpr int BonusRadius = 3;

    inline constexpr int BombCellsCount = 5;
    inline constexpr int RecolorExtraCellsCount = 2;

    inline constexpr int StartMoves = 10;
    inline constexpr int ScorePerCell = 10;
}