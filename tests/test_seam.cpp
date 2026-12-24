#include "doctest.h"

#include <stdexcept>

#include "seam.h"

// These are skipped until you write each function.
// Delete "* doctest::skip()" to switch a test on.

namespace {
EnergyMap trap_grid() {
    // Greedy starts at the 1 and gets stuck next to the 9s (cost 19).
    // The best seam goes straight down the 2s (cost 6).
    EnergyMap energy(4, 3);
    energy.values = {1, 9, 9, 2,
                     9, 9, 9, 2,
                     9, 9, 9, 2};
    return energy;
}
} // namespace

TEST_CASE("DP finds the best seam where greedy would not" * doctest::skip()) {
    CHECK(find_vertical_seam(trap_grid()) == Seam{3, 3, 3});
}

TEST_CASE("ties pick the leftmost seam" * doctest::skip()) {
    CHECK(find_vertical_seam(EnergyMap(3, 3)) == Seam{0, 0, 0});
}

TEST_CASE("seam cost adds up the seam's pixels" * doctest::skip()) {
    CHECK(seam_cost(trap_grid(), Seam{3, 3, 3}) == doctest::Approx(6.0));
    CHECK(seam_cost(trap_grid(), Seam{0, 0, 0}) == doctest::Approx(19.0));
}

TEST_CASE("removing a seam drops the right pixel in each row" * doctest::skip()) {
    Image image(3, 2);
    for (int row = 0; row < 2; ++row)
        for (int col = 0; col < 3; ++col) image.at(row, col, 0) = static_cast<std::uint8_t>(row * 10 + col);

    const Image result = remove_vertical_seam(image, Seam{0, 1});
    REQUIRE(result.width == 2);
    REQUIRE(result.height == 2);
    CHECK(result.at(0, 0, 0) == 1);
    CHECK(result.at(0, 1, 0) == 2);
    CHECK(result.at(1, 0, 0) == 10);
    CHECK(result.at(1, 1, 0) == 12);
}

TEST_CASE("transpose swaps rows and columns" * doctest::skip()) {
    Image image(3, 2);
    image.at(0, 2, 1) = 77;
    const Image result = transpose(image);
    REQUIRE(result.width == 2);
    REQUIRE(result.height == 3);
    CHECK(result.at(2, 0, 1) == 77);
    CHECK(transpose(result).pixels == image.pixels);
}

TEST_CASE("carve reaches the target size" * doctest::skip()) {
    const Image result = carve(Image(6, 5), 4, 3);
    CHECK(result.width == 4);
    CHECK(result.height == 3);
}

TEST_CASE("carve rejects bad sizes" * doctest::skip()) {
    CHECK_THROWS_AS(carve(Image(4, 4), 0, 4), std::invalid_argument);
    CHECK_THROWS_AS(carve(Image(4, 4), 5, 4), std::invalid_argument);
}
