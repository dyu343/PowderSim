#pragma once
#include <vector>
#include "cell_types.h"
#include "constants.h"

class Grid {
private:
public:
    std::vector<Types::CellType> data;
    Grid();
};