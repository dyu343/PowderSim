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
        { 0,   0,   0,   0 },
        { 164, 148, 98, 255 },
        { 44,  144, 203, 255 },
        { 30,  30,  30,  255 },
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