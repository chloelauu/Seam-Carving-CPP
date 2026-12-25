#pragma once
#include <cstdint>
#include <vector>

#include "energy.h"
#include "image.h"
#include "seam.h"

// Removes seams one at a time and remembers them, so they can be put back.
// The web demo uses this to follow the sliders in both directions.
class Carver {
public:
    explicit Carver(Image image);

    int width() const { return sideways_ ? image_.height : image_.width; }
    int height() const { return sideways_ ? image_.width : image_.height; }
    int seams_removed() const { return static_cast<int>(history_.size()); }

    // Removing a vertical seam makes the image narrower, a horizontal one makes it shorter.
    void remove_seam(bool vertical);
    // Puts back the last seam. Does nothing if there is none.
    void undo();

    // The seam that remove_seam would take next.
    const Seam& next_seam(bool vertical);

    // These two are always the right way up.
    Image image() const;
    EnergyMap energy();

private:
    struct Step {
        bool sideways;
        Seam seam;
        std::vector<std::uint8_t> colours; // the removed pixels, 3 values per row
    };

    void turn(bool sideways);
    void refresh_energy();

    Image image_; // stored on its side while working on horizontal seams
    bool sideways_ = false;
    EnergyMap energy_;
    bool energy_ready_ = false;
    Seam next_;
    bool next_ready_ = false;
    std::vector<Step> history_;
};
