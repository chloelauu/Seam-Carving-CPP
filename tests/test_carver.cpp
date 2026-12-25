#include "doctest.h"

#include <stdexcept>

#include "carver.h"

namespace {
Image noisy_image(int width, int height) {
    Image image(width, height);
    unsigned value = 7;
    for (auto& pixel : image.pixels) {
        value = value * 1103515245u + 12345u;
        pixel = static_cast<std::uint8_t>(value >> 16);
    }
    return image;
}
} // namespace

TEST_CASE("Carver gives the same image as carve") {
    const Image image = noisy_image(14, 11);
    Carver carver(image);
    for (int i = 0; i < 5; i++) carver.remove_seam(true);
    for (int i = 0; i < 4; i++) carver.remove_seam(false);

    CHECK(carver.width() == 9);
    CHECK(carver.height() == 7);
    CHECK(carver.image().pixels == carve(image, 9, 7).pixels);
}

TEST_CASE("undoing every seam brings back the original") {
    const Image image = noisy_image(10, 8);
    Carver carver(image);
    // mix both directions, like someone playing with the sliders
    for (int i = 0; i < 6; i++) carver.remove_seam(i % 3 != 0);
    while (carver.seams_removed() > 0) carver.undo();

    CHECK(carver.width() == 10);
    CHECK(carver.height() == 8);
    CHECK(carver.image().pixels == image.pixels);
}

TEST_CASE("undo with nothing removed does nothing") {
    Carver carver(noisy_image(3, 3));
    carver.undo();
    CHECK(carver.width() == 3);
}

TEST_CASE("Carver won't remove the last column or row") {
    Carver carver(noisy_image(1, 1));
    CHECK_THROWS_AS(carver.remove_seam(true), std::logic_error);
    CHECK_THROWS_AS(carver.remove_seam(false), std::logic_error);
}
