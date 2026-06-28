#include <iostream>
#include <vector>
#include "raylib.h"
#include "cell_types.h"

#define GRID_WIDTH 10
#define GRID_HEIGHT 10

Types::CellType grid[GRID_WIDTH][GRID_HEIGHT];

int main() {
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "PowderSim");

    SetTargetFPS(60);

    Shader shader = LoadShader("shaders/simple.vs", "shaders/simple.fs");

    while (!WindowShouldClose())
    {   
        Rectangle viewport = {0, 0, 
            static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};

        ClearBackground(BLACK);

        std::vector<unsigned char> grid_data;
        grid_data.reserve(3 * GRID_WIDTH * GRID_HEIGHT);

        for (int h = 0; h < GRID_HEIGHT; ++h) {
            for (int w = 0; w < GRID_WIDTH; ++w) {
                grid_data.push_back(0); // R
                grid_data.push_back(255);   // G
                grid_data.push_back(0);   // B
            }
        }

        Image grid_image {};
        grid_image.width = GRID_WIDTH;
        grid_image.height = GRID_HEIGHT;
        grid_image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8;
        grid_image.mipmaps = 1;
        grid_image.data = grid_data.data();
        
        Texture2D grid_texture = LoadTextureFromImage(grid_image);
        SetTextureFilter(grid_texture, TEXTURE_FILTER_BILINEAR);

        int sampler2Dloc = GetShaderLocation(shader, "texture0");
        SetShaderValueTexture(shader, sampler2Dloc, grid_texture);

        BeginDrawing();

            BeginShaderMode(shader);
                DrawTextureRec(grid_texture, viewport, {0, 0}, WHITE);
            EndShaderMode();

            DrawFPS(20, 10);
        EndDrawing(); // Ends drawing; swaps framebuffer.

        UnloadTexture(grid_texture);
    }

    CloseWindow();

    return 0;
}
