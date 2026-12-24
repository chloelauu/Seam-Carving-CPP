#include "seam.h"

#include <stdexcept>

// TODO 2
// Hint: cost(row, col) = energy(row, col) + the cheapest of the (up to) three
// pixels above it. Then walk back up from the cheapest pixel in the last row.
// On a tie, pick the leftmost, like the Python version.
// Think about: do you need to keep the whole cost table, or only one row?
Seam find_vertical_seam(const EnergyMap& /*energy*/) {
    throw std::logic_error("find_vertical_seam: not written yet");
}

// TODO 3
double seam_cost(const EnergyMap& /*energy*/, const Seam& /*seam*/) {
    throw std::logic_error("seam_cost: not written yet");
}

// TODO 4
Image remove_vertical_seam(const Image& /*image*/, const Seam& /*seam*/) {
    throw std::logic_error("remove_vertical_seam: not written yet");
}

// TODO 5
Image transpose(const Image& /*image*/) {
    throw std::logic_error("transpose: not written yet");
}

// TODO 6
// Throw std::invalid_argument if a target is below 1 or larger than the image.
// Recompute the energy after every seam. Make it correct first, fast later.
Image carve(const Image& /*image*/, int /*target_width*/, int /*target_height*/) {
    throw std::logic_error("carve: not written yet");
}
