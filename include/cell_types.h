#pragma once
#include "raylib.h"

namespace Types {

    enum CellType {
        EMPTY,
        SAND,
        WATER,
        WALL,
        cell_count
    };

    inline constexpr Color CellTypeColors[cell_count] = {
        { 0,   0,   0,   255 },
        { 194, 178, 128, 255 },
        { 64,  164, 223, 255 },
        { 90,  90,  90,  255 }
    };

    inline constexpr Color GetCellTypeColor(CellType type) {
        return CellTypeColors[type];
    }
}