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

    auto tryMove = [&](int toY, int toX, CellType cellType) {
        // Check if writeGrid has not already been updated yet.
        if (readGrid.get(toY, toX) == CellType::EMPTY && writeGrid.get(toY, toX) == CellType::EMPTY) {
            writeGrid.put(toY, toX, cellType);
            return true;
        }
        return false;
    };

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
                } else if (readGrid.get(y + 1, x) == CellType::WATER) {
                    writeGrid.put(y, x, CellType::WATER);
                    writeGrid.put(y+1, x, CellType::SAND);
                } else {
                    writeGrid.put(y, x, CellType::SAND);
                }
            }

            // Read and write buffers are checked whenever two cells want to move into the same position.
            if (cell == CellType::WATER) {

                // Determine which horizontal direction is favoured to move to.
                const int horizontal = GetRandomValue(0, 1) == 0 ? -1 : 1;

                if (tryMove(y + 1, x, CellType::WATER)) {
                    continue;
                }

                if (horizontal == -1) {
                    if (tryMove(y + 1, x - 1, CellType::WATER) ||
                        tryMove(y + 1, x + 1, CellType::WATER) ||
                        tryMove(y, x - 1, CellType::WATER) ||
                        tryMove(y, x + 1, CellType::WATER)) {
                        continue;
                    }
                } else {
                    if (tryMove(y + 1, x + 1, CellType::WATER) ||
                        tryMove(y + 1, x - 1, CellType::WATER) ||
                        tryMove(y, x + 1, CellType::WATER) ||
                        tryMove(y, x - 1, CellType::WATER)) {
                        continue;
                    }
                }

                writeGrid.put(y, x, CellType::WATER);
            }
        }
    }

    // Swap buffers
    this->currentIndex = 1 - currentIndex;
}