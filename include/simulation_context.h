#pragma once
#include <vector>
#include "cell_types.h"
#include "constants.h"
#include "grid.h"

class SimulationContext {
private:
    Grid grid;
    SimulationContext();
public:
    static SimulationContext& get();
    Grid& getGrid();
    
    void handleInput();
    void step();
};