#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>

#include "energy.h"
#include "image.h"
#include "seam.h"

namespace {

int usage() {
    std::cerr << "Usage:\n"
              << "  seamcarver info  <input>\n"
              << "  seamcarver carve <input> <output.png> <width> <height>\n";
    return 1;
}

// Prints numbers you can compare with the Python version.
int info(const std::string& path) {
    const Image image = load_image(path);
    std::cout << "size: " << image.width << " x " << image.height << "\n";

    const EnergyMap energy = compute_energy(image);
    double total = 0.0;
    for (double value : energy.values) total += value;
    std::cout << std::fixed << std::setprecision(3) << "total energy: " << total << "\n";
    std::cout << "best seam cost: " << seam_cost(energy, find_vertical_seam(energy)) << "\n";
    return 0;
}

int resize(const std::string& in, const std::string& out, int width, int height) {
    const Image image = load_image(in);

    const auto start = std::chrono::steady_clock::now();
    const Image result = carve(image, width, height);
    const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;

    save_png(result, out);
    std::cout << image.width << " x " << image.height << " -> " << result.width << " x " << result.height
              << " in " << elapsed.count() << " ms\n";
    return 0;
}

} // namespace

int main(int argc, char** argv) {
    try {
        const std::string command = argc > 1 ? argv[1] : "";
        if (command == "info" && argc == 3) return info(argv[2]);
        if (command == "carve" && argc == 6) return resize(argv[2], argv[3], std::stoi(argv[4]), std::stoi(argv[5]));
        return usage();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
}
