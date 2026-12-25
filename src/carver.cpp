#include "carver.h"

#include <stdexcept>
#include <utility>

Carver::Carver(Image image) : image_(std::move(image)) {}

void Carver::turn(bool sideways) {
    if (sideways == sideways_) return;
    image_ = transpose(image_);
    sideways_ = sideways;
    energy_ready_ = false;
    next_ready_ = false;
}

void Carver::refresh_energy() {
    if (energy_ready_) return;
    energy_ = compute_energy(image_);
    energy_ready_ = true;
}

const Seam& Carver::next_seam(bool vertical) {
    turn(!vertical);
    if (!next_ready_) {
        refresh_energy();
        next_ = find_vertical_seam(energy_);
        next_ready_ = true;
    }
    return next_;
}

void Carver::remove_seam(bool vertical) {
    if ((vertical ? width() : height()) <= 1) throw std::logic_error("Image is already 1 pixel across");
    Step step{!vertical, next_seam(vertical), {}};

    // keep the removed colours so undo can put them back
    step.colours.reserve(step.seam.size() * 3);
    for (int row = 0; row < image_.height; row++) {
        for (int channel = 0; channel < 3; channel++) {
            step.colours.push_back(image_.at(row, step.seam[row], channel));
        }
    }

    image_ = remove_vertical_seam(image_, step.seam);
    energy_ = update_energy(image_, energy_, step.seam);
    next_ready_ = false;
    history_.push_back(std::move(step));
}

void Carver::undo() {
    if (history_.empty()) return;
    const Step step = std::move(history_.back());
    history_.pop_back();
    turn(step.sideways);

    Image wider(image_.width + 1, image_.height);
    for (int row = 0; row < wider.height; row++) {
        for (int col = 0; col < wider.width; col++) {
            for (int channel = 0; channel < 3; channel++) {
                if (col == step.seam[row]) {
                    wider.at(row, col, channel) = step.colours[static_cast<std::size_t>(row) * 3 + channel];
                } else {
                    // pixels right of the seam move back by one
                    wider.at(row, col, channel) = image_.at(row, col < step.seam[row] ? col : col - 1, channel);
                }
            }
        }
    }
    image_ = std::move(wider);
    energy_ready_ = false;
    next_ready_ = false;
}

Image Carver::image() const {
    return sideways_ ? transpose(image_) : image_;
}

EnergyMap Carver::energy() {
    refresh_energy();
    if (!sideways_) return energy_;
    EnergyMap upright(energy_.height, energy_.width);
    for (int row = 0; row < energy_.height; row++) {
        for (int col = 0; col < energy_.width; col++) {
            upright.at(col, row) = energy_.at(row, col);
        }
    }
    return upright;
}
