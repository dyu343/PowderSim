#include <iostream>
#include <vector>
#include <cstdint>
#include <cmath>
#include <chrono>
#include <string>
#include "raylib.h"
#include "simulation_context.h"
#include "cell_types.h"
#include "constants.h"
#include "render_util.h"


int main() {
    using namespace constants;

    constexpr unsigned int screenWidth = 800;
    constexpr unsigned int screenHeight = 800;

    SimulationContext context = SimulationContext::get();

    // Maps grid data to 8-bit RGB colours. 
    // Chunks of 3 representing colours for a pixel.
    std::vector<std::uint8_t> color_buffer;
    color_buffer.reserve(3 * GRID_WIDTH * GRID_HEIGHT);

    InitWindow(screenWidth, screenHeight, "Powder Game");

    SetTargetFPS(120);

    Shader shader = LoadShader("shaders/vert.vs", "shaders/frag.fs");
    int time_location = GetShaderLocation(shader, "iTime");

    Texture2D grid_texture = RenderUtils::generateTexture(color_buffer);

    float accumulator = 0.0f;
    constexpr float stepInterval = 1.0f / 30.0f;

    while (!WindowShouldClose())
    {   
        float dt = GetFrameTime();
        accumulator += dt;

        Rectangle viewport = {0, 0, 
            static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};

        ClearBackground(BLACK);
    
        // Populate color buffer
        RenderUtils::generateColorBuffer(color_buffer, context.getGrid());
    
        int sampler2Dloc = GetShaderLocation(shader, "texture0");
        SetShaderValueTexture(shader, sampler2Dloc, grid_texture);
        float time_seconds = GetTime();
        SetShaderValue(shader, time_location, &time_seconds, SHADER_UNIFORM_FLOAT);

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
            // selected_cell should be sufficiently small, such that it won't get allocated to the heap.
            std::string selected_cell {std::string(Types::getCellName(context.selected))};
            DrawText(TextFormat("SELECTED: %s (1-4 TO SWITCH)", selected_cell.c_str()), 20, 40, 20, RAYWHITE);
        EndDrawing(); // Ends drawing; swaps framebuffer.

        context.pollInput();

        while (accumulator >= stepInterval) {
            context.step(stepInterval);
            accumulator -= stepInterval;
        }

        // Update active texture to current state of grid.
        UpdateTexture(grid_texture, color_buffer.data());
    }

    UnloadTexture(grid_texture);
    CloseWindow();

    return 0;
}
