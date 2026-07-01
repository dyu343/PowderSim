#pragma once
#include <vector>
#include "cell_types.h"
#include "constants.h"
#include "grid.h"

class SimulationContext {
private:
    // maintain two grids for double buffering.
    // this ensures state gets updated cleanly within our step function.
    Grid grids[2];
    int currentIndex = 0;
    Grid& currentGrid();
    Grid& nextGrid();
public:
    static SimulationContext& get();
    Types::CellType selected = Types::CellType::SAND;
    Grid& getGrid();
    void pollInput();
    void step(float dt);
};