#pragma once
#include <vector>
#include "cell_types.h"
#include "constants.h"
#include "grid.h"

class SimulationContext {
private:
    Grid grid;
public:
    static SimulationContext& get();
    Grid& getGrid();

    void pollInput();
    void step();
};