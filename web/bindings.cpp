// The functions JavaScript can call. Pixels cross over as RGBA, which is what a canvas uses.
#include <emscripten/emscripten.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>

#include "carver.h"

namespace {
std::unique_ptr<Carver> carver;
std::vector<std::uint8_t> buffer;
int load_width = 0;
int load_height = 0;
} // namespace

extern "C" {

// Loading takes two calls: JavaScript fills the buffer in between.
EMSCRIPTEN_KEEPALIVE std::uint8_t* load_begin(int width, int height) {
    load_width = width;
    load_height = height;
    buffer.assign(static_cast<std::size_t>(width) * height * 4, 0);
    return buffer.data();
}

EMSCRIPTEN_KEEPALIVE void load_end() {
    Image image(load_width, load_height);
    for (std::size_t i = 0; i < image.pixels.size() / 3; i++) {
        for (int channel = 0; channel < 3; channel++) image.pixels[i * 3 + channel] = buffer[i * 4 + channel];
    }
    carver = std::make_unique<Carver>(std::move(image));
}

EMSCRIPTEN_KEEPALIVE int current_width() { return carver->width(); }
EMSCRIPTEN_KEEPALIVE int current_height() { return carver->height(); }
EMSCRIPTEN_KEEPALIVE int seams_removed() { return carver->seams_removed(); }
EMSCRIPTEN_KEEPALIVE void remove_seam(int vertical) { carver->remove_seam(vertical != 0); }
EMSCRIPTEN_KEEPALIVE void undo_seam() { carver->undo(); }

// show_energy: 0 = photo, 1 = energy map
// seam: 0 = none, 1 = next vertical seam in red, 2 = next horizontal seam in red
EMSCRIPTEN_KEEPALIVE std::uint8_t* render(int show_energy, int seam) {
    const int width = carver->width();
    const int height = carver->height();
    buffer.assign(static_cast<std::size_t>(width) * height * 4, 255);
    auto pixel = [&](int row, int col) { return &buffer[(static_cast<std::size_t>(row) * width + col) * 4]; };

    if (show_energy) {
        const EnergyMap energy = carver->energy();
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                // the highest possible energy is about 1530; the square root brings out faint edges
                const double level = std::sqrt(std::min(energy.at(row, col) / 1530.0, 1.0));
                std::fill_n(pixel(row, col), 3, static_cast<std::uint8_t>(level * 255.0));
            }
        }
    } else {
        const Image image = carver->image();
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                for (int channel = 0; channel < 3; channel++) pixel(row, col)[channel] = image.at(row, col, channel);
            }
        }
    }

    if (seam != 0) {
        const bool vertical = seam == 1;
        const Seam& path = carver->next_seam(vertical);
        for (int i = 0; i < static_cast<int>(path.size()); i++) {
            std::uint8_t* p = vertical ? pixel(i, path[i]) : pixel(path[i], i);
            p[0] = 255;
            p[1] = 40;
            p[2] = 60;
        }
    }
    return buffer.data();
}

} // extern "C"
