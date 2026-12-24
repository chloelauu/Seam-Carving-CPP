#include "image.h"

#include <memory>
#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

Image::Image(int w, int h) : width(w), height(h) {
    if (w <= 0 || h <= 0) throw std::invalid_argument("Image size must be positive");
    pixels.resize(static_cast<std::size_t>(w) * h * 3);
}

Image load_image(const std::string& path) {
    int w = 0, h = 0, channels_in_file = 0;
    // The 3 asks stb to convert everything to RGB. unique_ptr frees it for us.
    std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> data(
        stbi_load(path.c_str(), &w, &h, &channels_in_file, 3), stbi_image_free);
    if (!data) throw std::runtime_error("Could not load " + path + ": " + stbi_failure_reason());

    Image image(w, h);
    image.pixels.assign(data.get(), data.get() + image.pixels.size());
    return image;
}

void save_png(const Image& image, const std::string& path) {
    const int stride = image.width * 3;
    if (!stbi_write_png(path.c_str(), image.width, image.height, 3, image.pixels.data(), stride))
        throw std::runtime_error("Could not save " + path);
}
