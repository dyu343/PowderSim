#include "simulation_context.h"

SimulationContext::SimulationContext() {

}

SimulationContext& SimulationContext::get() {
    static SimulationContext context;
    return context;
}

Grid& SimulationContext::getGrid() {
    return this->grid;
}