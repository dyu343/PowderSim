#include "render_util.h"

void RenderUtils::generateColorBuffer(std::vector<std::uint8_t>& color_buffer, Types::CellType (&grid)[constants::GRID_WIDTH][constants::GRID_HEIGHT]) {
    using namespace constants;
    using namespace Types;

    color_buffer.clear();

    for (int h = 0; h < GRID_HEIGHT; ++h) {
        for (int w = 0; w < GRID_WIDTH; ++w) {
            CellType cell_type = grid[w][h];

            color_buffer.push_back(CellTypeColors[cell_type].r);
            color_buffer.push_back(CellTypeColors[cell_type].g);
            color_buffer.push_back(CellTypeColors[cell_type].b);
        }
    }

}

Texture2D RenderUtils::generateTexture(std::vector<std::uint8_t>& color_buffer) {
    Image grid_image {};
    grid_image.width = constants::GRID_WIDTH;
    grid_image.height = constants::GRID_HEIGHT;
    grid_image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8;
    grid_image.mipmaps = 1;
    grid_image.data = color_buffer.data();
    
    return LoadTextureFromImage(grid_image);
}