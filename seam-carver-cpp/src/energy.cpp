#include "energy.h"

#include <stdexcept>

// TODO 1
// Follow these rules exactly, so the results match the Python team version:
//   - gray = 0.299 R + 0.587 G + 0.114 B, kept as a double (no rounding)
//   - pixels outside the image use the nearest edge pixel
//   - energy = |Gx| + |Gy|
//
//   Gx = -1 0 1      Gy = -1 -2 -1
//        -2 0 2            0  0  0
//        -1 0 1            1  2  1
EnergyMap compute_energy(const Image& /*image*/) {
    throw std::logic_error("compute_energy: not written yet");
}
