#include "simulation_context.h"

SimulationContext& SimulationContext::get() {
    static SimulationContext context;
    return context;
}

Grid& SimulationContext::currentGrid() {
    return grids[currentIndex];
}

Grid& SimulationContext::nextGrid() {
    return grids[1 - currentIndex];
}

Grid& SimulationContext::getGrid() {
    return currentGrid();
}

void SimulationContext::pollInput() {
    using namespace constants;

    if (IsKeyPressed(KEY_ONE))
        selected = Types::CellType::SAND;
    if (IsKeyPressed(KEY_TWO))
        selected = Types::CellType::WATER;
    if (IsKeyPressed(KEY_THREE))
        selected = Types::CellType::WALL;
    if (IsKeyPressed(KEY_FOUR))
        selected = Types::CellType::EMPTY;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        int grid_x = static_cast<float> (GetMouseX()) / GetScreenWidth() * GRID_WIDTH;
        int grid_y = static_cast<float> (GetMouseY()) / GetScreenHeight() * GRID_HEIGHT;

        if (grid_x < GRID_WIDTH - 1 && grid_x >= 0 && 
            grid_y < GRID_HEIGHT - 1 && grid_y >= 0) 
        {
            getGrid().put(grid_y, grid_x, selected);
            getGrid().put(grid_y-1, grid_x, selected);
            getGrid().put(grid_y+1, grid_x, selected);
            getGrid().put(grid_y, grid_x-1, selected);
            getGrid().put(grid_y, grid_x+1, selected);
        }
    }
};

#include <iostream>

void SimulationContext::step(float dt) {
    using Types::CellType;

    Grid& readGrid = currentGrid();
    Grid& writeGrid = nextGrid();

    writeGrid.clear();

    for (int y {0}; y < constants::GRID_HEIGHT; ++y) {
        for (int x {0}; x < constants::GRID_WIDTH; ++x) {
            // Current cell being checked.
            CellType cell = readGrid.get(y, x);

            if (cell == CellType::EMPTY) continue;

            if (cell == CellType::WALL)
                writeGrid.put(y, x, CellType::WALL);

            if (cell == CellType::SAND) {
                if (readGrid.get(y+1, x) == CellType::EMPTY) {
                    writeGrid.put(y+1, x, CellType::SAND);
                } else if (readGrid.get(y+1, x-1) == CellType::EMPTY) {
                    writeGrid.put(y+1, x-1, CellType::SAND);
                } else if (readGrid.get(y+1, x+1) == CellType::EMPTY) {
                    writeGrid.put(y+1, x+1, CellType::SAND);
                } else {
                    writeGrid.put(y, x, CellType::SAND);
                }
            }

            // Have to check both read and write buffers in cases where cells want to move into the same spot, but
            // readGrid state is inconsistent.
            if (cell == CellType::WATER) {
                if (readGrid.get(y+1, x) == CellType::EMPTY) {
                    writeGrid.put(y+1, x, CellType::WATER);
                } else if (readGrid.get(y+1, x-1) == CellType::EMPTY) {
                    writeGrid.put(y+1, x-1, CellType::WATER);
                } else if (readGrid.get(y+1, x+1) == CellType::EMPTY) {
                    writeGrid.put(y+1, x+1, CellType::WATER);
                } else if (readGrid.get(y, x-1) == CellType::EMPTY && writeGrid.get(y, x-1) == CellType::EMPTY) {
                    writeGrid.put(y, x-1, CellType::WATER);
                } else if (readGrid.get(y, x+1) == CellType::EMPTY && writeGrid.get(y, x+1) == CellType::EMPTY) {
                    writeGrid.put(y, x+1, CellType::WATER);
                } else {
                    writeGrid.put(y, x, CellType::WATER);
                }
            }
        }
    }

    // Swap buffers
    this->currentIndex = 1 - currentIndex;
}