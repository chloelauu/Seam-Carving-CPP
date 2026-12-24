#include "energy.h"
#include <algorithm>
#include <stdexcept>
#include <cmath>

// Follow these rules exactly, so the results match the Python team version:
//   - gray = 0.299 R + 0.587 G + 0.114 B, kept as a double (no rounding)
//   - pixels outside the image use the nearest edge pixel
//   - energy = |Gx| + |Gy|
//
//   Gx = -1 0 1      Gy = -1 -2 -1
//        -2 0 2            0  0  0
//        -1 0 1            1  2  1
EnergyMap compute_energy(const Image& image) {
    EnergyMap gray(image.width, image.height);

    for (int row = 0; row < image.height; row++) {
        for (int col = 0; col < image.width; col++) {
            gray.at(row, col) = 0.299 * image.at(row, col, 0) + 0.587 * image.at(row, col, 1) + 0.114 * image.at(row, col, 2);
        }
    }

    auto gray_at = [&](int row, int col) {
        row = std::clamp(row, 0, gray.height - 1);
        col = std::clamp(col, 0, gray.width - 1);
        return gray.at(row, col);
        };

    EnergyMap energy(image.width, image.height);

    for (int row = 0; row < image.height; row++) {
        for (int col = 0; col < image.width; col++) {
            double gx = -gray_at(row - 1, col - 1) + gray_at(row - 1, col + 1) - 2 * gray_at(row, col - 1) + 2 * gray_at(row, col + 1) - gray_at(row + 1, col - 1) + gray_at(row + 1, col + 1);
            double gy = -gray_at(row - 1, col - 1) -2 * gray_at(row - 1, col) - gray_at(row - 1, col + 1) + gray_at(row + 1, col - 1) + 2 * gray_at(row + 1, col) + gray_at(row + 1, col + 1);

            energy.at(row, col) = std::abs(gx) + std::abs(gy);
        }
    }

    return energy;
}
