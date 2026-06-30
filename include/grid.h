#pragma once
#include <vector>
#include "cell_types.h"
#include "constants.h"

class Grid {
private:
public:
    std::vector<Types::CellType> data;
    Grid();
    void put(int row, int col, Types::CellType cell_type);
    Types::CellType get(int row, int col);
};