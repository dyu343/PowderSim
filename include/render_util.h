#pragma once
#include <cstdint>
#include <vector>
#include <raylib.h>

#include "cell_types.h"
#include "constants.h"

namespace RenderUtils {
    /* 
        Maps grid data to pixel color. At the moment, raylib's API does not support sending
        arbitrary vertex data to the GPU, so we cannot offload this work to the GPU.
    */
    void generateColorBuffer(
        std::vector<std::uint8_t>& color_buffer, 
        const Grid& grid
    );

    Texture2D generateTexture(std::vector<std::uint8_t>& color_buffer);
}