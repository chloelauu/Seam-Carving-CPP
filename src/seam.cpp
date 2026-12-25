#include "seam.h"
#include <algorithm>
#include <stdexcept>

// Lowest-energy vertical seam, using dynamic programming.
Seam find_vertical_seam(const EnergyMap& energy) {
    // cost = cheapest total energy to reach each pixel from the top row
    EnergyMap cost = energy;
    for (int row = 1; row < energy.height; row++) {
        for (int col = 0; col < energy.width; col++) {
            double best = cost.at(row - 1, col); // straight up
            if (col > 0) best = std::min(best, cost.at(row - 1, col - 1)); // up-left
            if (col < energy.width - 1) best = std::min(best, cost.at(row - 1, col + 1)); // up-right
            cost.at(row, col) = energy.at(row, col) + best;
        }
    }

    // the seam ends at the cheapest pixel in the last row
    Seam seam(energy.height);
    const int last = energy.height - 1;
    int col = 0;
    for (int c = 1; c < energy.width; c++) {
        if (cost.at(last, c) < cost.at(last, col)) col = c;
    }
    seam[last] = col;

    // walk back up, stepping to the cheapest pixel above each time
    for (int row = last - 1; row >= 0; row--) {
        const int left = std::max(col - 1, 0);
        const int right = std::min(col + 1, energy.width - 1);
        int best_col = left; // ties keep the leftmost pixel
        for (int c = left + 1; c <= right; c++) {
            if (cost.at(row, c) < cost.at(row, best_col)) best_col = c;
        }
        col = best_col;
        seam[row] = col;
    }
    return seam;
}

// Adds up the energy of every pixel on the seam.
double seam_cost(const EnergyMap& energy, const Seam& seam) {
    double total = 0.0;
    for (int row = 0; row < energy.height; row++) {
        total += energy.at(row, seam[row]);
    }
    return total;
}

// Returns a copy that is one pixel narrower.
Image remove_vertical_seam(const Image& image, const Seam& seam) {
    Image result(image.width - 1, image.height);
    for (int row = 0; row < image.height; row++) {
        for (int col = 0; col < result.width; col++) {
            // pixels right of the seam shift left by one
            const int from = col < seam[row] ? col : col + 1;
            for (int channel = 0; channel < 3; channel++) {
                result.at(row, col, channel) = image.at(row, from, channel);
            }
        }
    }
    return result;
}

// Swaps rows and columns, so horizontal seams can reuse the vertical code.
Image transpose(const Image& image) {
    Image result(image.height, image.width);
    for (int row = 0; row < image.height; row++) {
        for (int col = 0; col < image.width; col++) {
            for (int channel = 0; channel < 3; channel++) {
                result.at(col, row, channel) = image.at(row, col, channel);
            }
        }
    }
    return result;
}

// Removes vertical seams until the image reaches the target width.
static Image shrink_width(Image image, int target_width) {
    EnergyMap energy = compute_energy(image);
    while (image.width > target_width) {
        const Seam seam = find_vertical_seam(energy);
        image = remove_vertical_seam(image, seam);
        energy = update_energy(image, energy, seam);
    }
    return image;
}

// Removes seams until the image reaches the target size.
Image carve(const Image& image, int target_width, int target_height) {
    if (target_width < 1 || target_width > image.width || target_height < 1 || target_height > image.height) {
        throw std::invalid_argument("Target size must be between 1 and the image size");
    }

    // turn the image on its side for the second pass, so its height becomes the width
    const Image narrowed = shrink_width(image, target_width);
    return transpose(shrink_width(transpose(narrowed), target_height));
}