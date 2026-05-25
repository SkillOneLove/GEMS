#pragma once

#include "Position.h"

struct FallMove
{
    Position from;
    Position to;

    int color = 0;
    bool isNewCell = false;
};