#pragma once
#include "raylib.h"
#include <string_view>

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
        { 90,  90,  90,  255 },
    };

    constexpr std::string_view getCellName(CellType type) {
        switch (type) {
            case CellType::EMPTY: 
                return "EMPTY";
            case CellType::SAND:
                return "SAND";
            case CellType::WATER:
                return "WATER";
            case CellType::WALL:
                return "WALL";
            default:
                return "NONE";
        }
    }

    inline constexpr Color GetCellTypeColor(CellType type) {
        return CellTypeColors[type];
    }
}