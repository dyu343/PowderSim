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

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        int grid_x = static_cast<float> (GetMouseX()) / GetScreenWidth() * GRID_WIDTH;
        int grid_y = static_cast<float> (GetMouseY()) / GetScreenHeight() * GRID_HEIGHT;

        if (grid_x < GRID_WIDTH - 1 && grid_x >= 0 && 
            grid_y < GRID_HEIGHT - 1 && grid_y >= 0 &&
            getGrid().get(grid_y, grid_x) == Types::CellType::EMPTY) 
        {
            getGrid().put(grid_y, grid_x, selected);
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

            if (cell == CellType::SAND &&
                y < constants::GRID_HEIGHT-1 &&
                readGrid.get(y + 1, x) == CellType::EMPTY) 
            {
                writeGrid.put(y + 1, x, cell);
            } else {
                writeGrid.put(y, x, cell);
            }
        }
    }

    // Swap buffers
    this->currentIndex = 1 - currentIndex;
}