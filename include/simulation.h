#include "cell_types.h"
#include "constants.h"

class Simulation {
private:
    Types::CellType grid[constants::GRID_WIDTH][constants::GRID_HEIGHT];
public:
    void handleInput();
    void step();
};