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

// Same result as compute_energy(image), but only rescores the pixels beside the removed seam.
// image is the picture after the seam was removed, old_energy is from before.
EnergyMap update_energy(const Image& image, const EnergyMap& old_energy, const std::vector<int>& seam);
