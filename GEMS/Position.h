#pragma once

struct Position
{
    int row = -1;
    int col = -1;
};

inline bool operator==(Position a, Position b)
{
    return a.row == b.row && a.col == b.col;
}