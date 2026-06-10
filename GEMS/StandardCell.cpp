#include "StandardCell.h"

StandardCell::StandardCell(int color)
    : Cell(color)
{
}

std::unique_ptr<Cell> StandardCell::clone() const
{
    return std::make_unique<StandardCell>(*this);
}
