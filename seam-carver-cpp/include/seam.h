#pragma once
#include <vector>

#include "energy.h"
#include "image.h"

// A vertical seam holds one column index per row: seam[row] = col.
using Seam = std::vector<int>;

// Lowest-energy vertical seam, using dynamic programming.
Seam find_vertical_seam(const EnergyMap& energy);

// Sum of the energy of every pixel on the seam.
double seam_cost(const EnergyMap& energy, const Seam& seam);

// Returns a copy that is one pixel narrower.
Image remove_vertical_seam(const Image& image, const Seam& seam);

// Swaps rows and columns, so horizontal seams can reuse the vertical code.
Image transpose(const Image& image);

// Removes seams until the image reaches the target size.
Image carve(const Image& image, int target_width, int target_height);
