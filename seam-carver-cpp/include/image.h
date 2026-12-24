#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

// RGB image, 8 bits per channel, stored row by row.
struct Image {
    int width = 0;
    int height = 0;
    std::vector<std::uint8_t> pixels; // size = width * height * 3

    Image() = default;
    Image(int w, int h);

    // channel: 0 = red, 1 = green, 2 = blue
    std::uint8_t& at(int row, int col, int channel) { return pixels[index(row, col, channel)]; }
    std::uint8_t at(int row, int col, int channel) const { return pixels[index(row, col, channel)]; }

private:
    std::size_t index(int row, int col, int channel) const {
        return (static_cast<std::size_t>(row) * width + col) * 3 + channel;
    }
};

// Both throw std::runtime_error if the file can't be read or written.
Image load_image(const std::string& path);
void save_png(const Image& image, const std::string& path);
