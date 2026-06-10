#pragma once

#include "Cell.h"

class StandardCell final : public Cell
{
public:
    explicit StandardCell(int color = 0);

    std::unique_ptr<Cell> clone() const override;
};
