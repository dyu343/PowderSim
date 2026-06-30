#include <iostream>
#include "grid.h"

Grid::Grid() {
    std::cout << "GRID: Initializing grid..\n";

    // Reserve space, and initialize with EMPTY cell grids.
    this->data.reserve(constants::GRID_WIDTH * constants::GRID_HEIGHT);
    this->data.resize(constants::GRID_WIDTH * constants::GRID_HEIGHT, Types::CellType::EMPTY);
}