#include <iostream>
#include <vector>
#include <cstdint>
#include <cmath>
#include "raylib.h"
#include "cell_types.h"
#include "constants.h"
#include "render_util.h"

void pollInput(Types::CellType (&grid)[constants::GRID_WIDTH][constants::GRID_HEIGHT]) {
    using namespace constants;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        int grid_x = static_cast<float> (GetMouseX()) / GetScreenWidth() * GRID_WIDTH;
        int grid_y = static_cast<float> (GetMouseY()) / GetScreenHeight() * GRID_HEIGHT;

        std::cout << grid_x << "," << grid_y << "\n";

        if (grid_x < GRID_WIDTH - 1 && grid_x >= 0 && 
            grid_y < GRID_HEIGHT - 1 && grid_y >= 0) 
        {
            grid[grid_x][grid_y] = Types::CellType::SAND;
        }
    }
};

int main() {
    using namespace constants;

    constexpr unsigned int screenWidth = 800;
    constexpr unsigned int screenHeight = 800;
    
    // Represents the state of the grid. Each element represents a cell type.
    Types::CellType grid[GRID_WIDTH][GRID_HEIGHT] = {};

    // Maps grid data to 8-bit RGB colours. 
    // Chunks of 3 representing colours for a pixel.
    std::vector<std::uint8_t> color_buffer;
    color_buffer.reserve(3 * GRID_WIDTH * GRID_HEIGHT);

    InitWindow(screenWidth, screenHeight, "PowderSim");

    SetTargetFPS(60);

    Shader shader = LoadShader("shaders/vert.vs", "shaders/frag.fs");

    Texture2D grid_texture = RenderUtils::generateTexture(color_buffer);

    while (!WindowShouldClose())
    {   
        Rectangle viewport = {0, 0, 
            static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};

        ClearBackground(BLACK);
    
        // Populate color buffer
        RenderUtils::generateColorBuffer(color_buffer, grid);
    
        int sampler2Dloc = GetShaderLocation(shader, "texture0");
        SetShaderValueTexture(shader, sampler2Dloc, grid_texture);

        BeginDrawing();
        
            BeginShaderMode(shader);
                DrawTexturePro(grid_texture, 
                    {0, 0, static_cast<float>(grid_texture.width), static_cast<float>(grid_texture.height)},
                    viewport,
                    {0,0},
                    0.0,
                    RAYWHITE
                );
            EndShaderMode();
            
            DrawFPS(20, 10);
        EndDrawing(); // Ends drawing; swaps framebuffer.

        pollInput(grid);

        // Update active texture to current state of grid.
        UpdateTexture(grid_texture, color_buffer.data());
    }

    UnloadTexture(grid_texture);
    CloseWindow();

    return 0;
}
