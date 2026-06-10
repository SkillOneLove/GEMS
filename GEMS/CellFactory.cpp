#include "CellFactory.h"

#include "BombBonusCell.h"
#include "Constants.h"
#include "RecolorBonusCell.h"
#include "StandardCell.h"

std::unique_ptr<Cell> CellFactory::createStandard(int color)
{
    return std::make_unique<StandardCell>(color);
}

std::unique_ptr<Cell> CellFactory::createRandom(
    int color,
    std::mt19937& randomGenerator
)
{
    std::uniform_int_distribution<int> bonusChanceDistribution(1, 100);

    if (bonusChanceDistribution(randomGenerator) > Constants::BonusDropChancePercent)
    {
        return std::make_unique<StandardCell>(color);
    }

    std::uniform_int_distribution<int> bonusTypeDistribution(0, 1);

    if (bonusTypeDistribution(randomGenerator) == 0)
    {
        return std::make_unique<RecolorBonusCell>(color);
    }

    return std::make_unique<BombBonusCell>(color);
}
