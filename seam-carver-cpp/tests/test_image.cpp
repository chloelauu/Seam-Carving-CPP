#include "doctest.h"

#include <filesystem>
#include <stdexcept>

#include "image.h"

TEST_CASE("a saved image loads back exactly the same") {
    Image image(3, 2);
    for (std::size_t i = 0; i < image.pixels.size(); ++i) image.pixels[i] = static_cast<std::uint8_t>(i * 10);

    const auto path = (std::filesystem::temp_directory_path() / "seam_carver_test.png").string();
    save_png(image, path);
    const Image loaded = load_image(path);
    std::filesystem::remove(path);

    CHECK(loaded.width == 3);
    CHECK(loaded.height == 2);
    CHECK(loaded.pixels == image.pixels);
}

TEST_CASE("loading a missing file throws") {
    CHECK_THROWS_AS(load_image("no_such_file.png"), std::runtime_error);
}
