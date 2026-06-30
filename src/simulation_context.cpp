#include "simulation_context.h"

SimulationContext& SimulationContext::get() {
    static SimulationContext context;
    return context;
}

Grid& SimulationContext::getGrid() {
    return this->grid;
}

void SimulationContext::pollInput() {
    using namespace constants;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        int grid_x = static_cast<float> (GetMouseX()) / GetScreenWidth() * GRID_WIDTH;
        int grid_y = static_cast<float> (GetMouseY()) / GetScreenHeight() * GRID_HEIGHT;

        if (grid_x < GRID_WIDTH - 1 && grid_x >= 0 && 
            grid_y < GRID_HEIGHT - 1 && grid_y >= 0) 
        {
            grid.put(grid_y, grid_x, Types::CellType::SAND);
        }
    }
};