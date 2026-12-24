#pragma once
#include <cstddef>
#include <vector>

#include "image.h"

// One energy value per pixel, stored row by row.
struct EnergyMap {
    int width = 0;
    int height = 0;
    std::vector<double> values;

    EnergyMap() = default;
    EnergyMap(int w, int h) : width(w), height(h), values(static_cast<std::size_t>(w) * h, 0.0) {}

    double& at(int row, int col) { return values[static_cast<std::size_t>(row) * width + col]; }
    double at(int row, int col) const { return values[static_cast<std::size_t>(row) * width + col]; }
};

// Sobel energy |Gx| + |Gy| on the grayscale image.
EnergyMap compute_energy(const Image& image);
