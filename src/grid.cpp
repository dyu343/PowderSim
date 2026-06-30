#include <iostream>
#include "constants.h"
#include "grid.h"

Grid::Grid() {
    std::cout << "GRID: Initializing grid..\n";

    // Reserve space, and initialize with EMPTY cell grids.
    this->data.reserve(constants::GRID_WIDTH * constants::GRID_HEIGHT);
    this->data.resize(constants::GRID_WIDTH * constants::GRID_HEIGHT, Types::CellType::EMPTY);
}

void Grid::put(int row, int col, Types::CellType cell_type) {
    this->data[row * constants::GRID_WIDTH + col] = cell_type;
}

Types::CellType Grid::get(int row, int col) {
    return this->data[row * constants::GRID_WIDTH + col];
}