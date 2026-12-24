# Seam Carver (C++)

Content-aware image resizing in C++20. It removes the least important paths of pixels ("seams") instead of scaling or cropping.

**Status:** in progress.

## Build and test

Needs CMake 3.16+ and a C++20 compiler (Visual Studio 2022, GCC or Clang).

```
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Run

On Windows with Visual Studio, the program is `build\Release\seamcarver.exe`. On Linux or macOS it is `build/seamcarver`.

```
seamcarver info photo.png
seamcarver carve photo.png output.png 400 300
```

## Progress

- [x] Image loading and saving
- [ ] Sobel energy map
- [ ] Best vertical seam (dynamic programming)
- [ ] Seam removal and horizontal seams
- [ ] Results match the Python version
- [ ] Benchmarks and optimisation
- [ ] Multithreading
- [ ] Dear ImGui app
- [ ] Object removal

## Check against the Python version

Use a PNG, because JPEG decoders can differ slightly. From the [team repo](https://github.com/chloelauu/seam-carving-t29):

```
python -c "import numpy as np; from PIL import Image; from seamcarve.core import *; e=energy_map(np.array(Image.open('assets/photos/coffee.png').convert('RGB'))); print(f'total energy: {e.sum():.3f}'); print(f'best seam cost: {seam_cost(e, dp_seam(e)):.3f}')"
```

`seamcarver info` on the same file should print the same two numbers.

## Credits

Solo C++ rewrite and extension of a 6-person Python team project (CSD3131, Team 29). My part in the original: graph cut (part 2) improvements, repo setup and merges.

Based on *Seam Carving for Content-Aware Image Resizing* (Avidan and Shamir, 2007). Uses [stb](https://github.com/nothings/stb) for images and [doctest](https://github.com/doctest/doctest) for tests.
