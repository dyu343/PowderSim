#include <iostream>
#include "constants.h"
#include "grid.h"

Grid::Grid() {
    std::cout << "GRID: Initializing grid..\n";

    // Reserve space, and initialize with EMPTY cell grids.
    data.reserve(constants::GRID_WIDTH * constants::GRID_HEIGHT);
    data.resize(constants::GRID_WIDTH * constants::GRID_HEIGHT, Types::CellType::EMPTY);
}

// Put cell_type @ row & column.
void Grid::put(int row, int col, Types::CellType cell_type) {
    if (col < 0 || col >= constants::GRID_WIDTH || row < 0 || row >= constants::GRID_HEIGHT)
        return;

    if (data[row * constants::GRID_WIDTH + col] == Types::CellType::EMPTY || cell_type == Types::CellType::EMPTY)
        data[row * constants::GRID_WIDTH + col] = cell_type;
}

// Get cell @ row and column
Types::CellType Grid::get(int row, int col) const {
    if (col < 0 || col >= constants::GRID_WIDTH || row < 0 || row >= constants::GRID_HEIGHT)
        return static_cast<Types::CellType>(-1);

    return data[row * constants::GRID_WIDTH + col];
}

// Swap cells at (row1, col1) and (row2, col2).
void Grid::swap(int row1, int col1, int row2, int col2) {
    Types::CellType cell1 = get(row1, col1);
    Types::CellType cell2 = get(row2, col2);

    put(row1, col1, cell2);
    put(row2, col2, cell1);
}

void Grid::clear() {
    std::fill(data.begin(), data.end(), Types::CellType::EMPTY);
}