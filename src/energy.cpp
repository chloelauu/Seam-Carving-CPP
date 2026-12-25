#include "energy.h"
#include <algorithm>
#include <cmath>

namespace {

    double to_gray(const Image& image, int row, int col) {
        return 0.299 * image.at(row, col, 0) + 0.587 * image.at(row, col, 1) + 0.114 * image.at(row, col, 2);
    }

    //   Gx = -1 0 1      Gy = -1 -2 -1
    //        -2 0 2            0  0  0
    //        -1 0 1            1  2  1
    // gray_at(row, col) must return the gray value of any pixel, even outside the image
    template <typename GrayAt>
    double sobel(const GrayAt& gray_at, int row, int col) {
        const double gx = -gray_at(row - 1, col - 1) + gray_at(row - 1, col + 1)
            - 2 * gray_at(row, col - 1) + 2 * gray_at(row, col + 1)
            - gray_at(row + 1, col - 1) + gray_at(row + 1, col + 1);
        const double gy = -gray_at(row - 1, col - 1) - 2 * gray_at(row - 1, col) - gray_at(row - 1, col + 1)
            + gray_at(row + 1, col - 1) + 2 * gray_at(row + 1, col) + gray_at(row + 1, col + 1);
        return std::abs(gx) + std::abs(gy);
    }

} // namespace

EnergyMap compute_energy(const Image& image) {
    EnergyMap gray(image.width, image.height);
    for (int row = 0; row < image.height; row++) {
        for (int col = 0; col < image.width; col++) {
            gray.at(row, col) = to_gray(image, row, col);
        }
    }

    // pixels outside the image use the nearest edge pixel
    auto gray_at = [&](int row, int col) {
        return gray.at(std::clamp(row, 0, gray.height - 1), std::clamp(col, 0, gray.width - 1));
        };

    EnergyMap energy(image.width, image.height);
    for (int row = 0; row < image.height; row++) {
        for (int col = 0; col < image.width; col++) {
            energy.at(row, col) = sobel(gray_at, row, col);
        }
    }
    return energy;
}

EnergyMap update_energy(const Image& image, const EnergyMap& old_energy, const std::vector<int>& seam) {
    auto gray_at = [&](int row, int col) {
        return to_gray(image, std::clamp(row, 0, image.height - 1), std::clamp(col, 0, image.width - 1));
        };

    EnergyMap energy(image.width, image.height);
    for (int row = 0; row < image.height; row++) {
        // copy the old scores, skipping the removed pixel
        const auto old_row = old_energy.values.begin() + static_cast<std::ptrdiff_t>(row) * old_energy.width;
        const auto new_row = energy.values.begin() + static_cast<std::ptrdiff_t>(row) * energy.width;
        std::copy(old_row, old_row + seam[row], new_row);
        std::copy(old_row + seam[row] + 1, old_row + old_energy.width, new_row + seam[row]);

        // Sobel looks one row up and down, so check where the seam was in those rows too
        const int above = seam[std::max(row - 1, 0)];
        const int below = seam[std::min(row + 1, image.height - 1)];
        const int first = std::max(std::min({ above, seam[row], below }) - 1, 0);
        const int last = std::min(std::max({ above, seam[row], below }), image.width - 1);
        for (int col = first; col <= last; col++) {
            energy.at(row, col) = sobel(gray_at, row, col);
        }
    }
    return energy;
}