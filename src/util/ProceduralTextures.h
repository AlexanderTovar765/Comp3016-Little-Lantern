#pragma once
#include <cstdint>
#include <vector>

namespace sr {

// This part of the code - CPU-side RGBA8 image. Kept free of OpenGL so generation can be unit-tested;
// gfx/Texture uploads it to the GPU.
struct ImageRGBA {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> pixels; // This part of the code - width * height * 4
};

// This part of the code - Seamlessly tiling "ancient stone block" texture (greyscale, tinted in the shader).
ImageRGBA makeStoneTexture(int size, uint32_t seed);

// This part of the code - Seamlessly tiling fine noise used as detail on the terrain.
ImageRGBA makeDetailTexture(int size, uint32_t seed);

} // This part of the code is for the namespace sr
