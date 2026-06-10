#pragma once

#include <memory>
#include <random>

#include "Cell.h"

class CellFactory
{
public:
    static std::unique_ptr<Cell> createStandard(int color);
    static std::unique_ptr<Cell> createRandom(int color, std::mt19937& randomGenerator);
};
