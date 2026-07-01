#include "simulation_context.h"
#include "render_util.h"

using std::vector;

void RenderUtils::generateColorBuffer(vector<std::uint8_t>& color_buffer, const Grid& grid) {
    using namespace constants;
    using namespace Types;

    color_buffer.clear();

    for (int r {0}; r < GRID_HEIGHT; ++r) {
        for (int c {0}; c < GRID_WIDTH; ++c) {
            CellType cell_type = grid.get(r, c);

            color_buffer.push_back(CellTypeColors[cell_type].r);
            color_buffer.push_back(CellTypeColors[cell_type].g);
            color_buffer.push_back(CellTypeColors[cell_type].b);
        }
    }
}

Texture2D RenderUtils::generateTexture(vector<std::uint8_t>& color_buffer) {
    Image grid_image {};
    grid_image.width = constants::GRID_WIDTH;
    grid_image.height = constants::GRID_HEIGHT;
    grid_image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8;
    grid_image.mipmaps = 1;
    grid_image.data = color_buffer.data();
    
    return LoadTextureFromImage(grid_image);
}