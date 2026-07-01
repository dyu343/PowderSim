#pragma once
#include <vector>
#include "cell_types.h"
#include "constants.h"

class Grid {
private:
public:
    std::vector<Types::CellType> data;
    Grid();
    Types::CellType get(int row, int col) const;
    void put(int row, int col, Types::CellType cell_type);
    void swap(int row1, int col1, int row2, int col2);
    void clear();
};