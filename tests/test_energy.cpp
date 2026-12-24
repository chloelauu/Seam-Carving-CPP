#include "doctest.h"

#include "energy.h"

// These are skipped until you write compute_energy.
// Delete "* doctest::skip()" to switch a test on.

TEST_CASE("a flat image has no energy") {
    Image image(4, 3);
    for (auto& value : image.pixels) value = 120;
    for (double value : compute_energy(image).values) CHECK(value == doctest::Approx(0.0));
}

TEST_CASE("energy is high along a vertical edge") {
    // Each row is black, black, white, white.
    Image image(4, 3);
    for (int row = 0; row < 3; ++row)
        for (int col = 2; col < 4; ++col)
            for (int channel = 0; channel < 3; ++channel) image.at(row, col, channel) = 255;

    const EnergyMap energy = compute_energy(image);
    REQUIRE(energy.width == 4);
    REQUIRE(energy.height == 3);
    for (int row = 0; row < 3; ++row) {
        CHECK(energy.at(row, 0) == doctest::Approx(0.0));
        CHECK(energy.at(row, 1) == doctest::Approx(1020.0)); // (1 + 2 + 1) * 255
        CHECK(energy.at(row, 2) == doctest::Approx(1020.0));
        CHECK(energy.at(row, 3) == doctest::Approx(0.0));
    }
}

TEST_CASE("energy is high along a horizontal edge") {
    // Top two rows black, bottom two rows white.
    Image image(3, 4);
    for (int row = 2; row < 4; ++row)
        for (int col = 0; col < 3; ++col)
            for (int channel = 0; channel < 3; ++channel) image.at(row, col, channel) = 255;

    const EnergyMap energy = compute_energy(image);
    for (int col = 0; col < 3; ++col) {
        CHECK(energy.at(0, col) == doctest::Approx(0.0));
        CHECK(energy.at(1, col) == doctest::Approx(1020.0));
        CHECK(energy.at(2, col) == doctest::Approx(1020.0));
        CHECK(energy.at(3, col) == doctest::Approx(0.0));
    }
}
