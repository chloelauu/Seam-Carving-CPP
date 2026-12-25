# Seam Carver (C++)

Content-aware image resizing in C++20. It removes the least important paths of pixels ("seams") instead of scaling or cropping.

**[Try it in your browser](https://chloelauu.github.io/Seam-Carving-CPP/)**

## How it works

1. **Score every pixel** with a Sobel filter. Edges score high, plain areas score low.
2. **Find the cheapest seam**, a connected path of pixels, using dynamic programming.
3. **Remove it and repeat.** Only the pixels beside the removed seam get a new score.

Horizontal seams use the same code on the image turned sideways.

## Results

Resizing a 600 x 400 photo to 400 x 400 (200 seams):

| Version | Time |
|---|---|
| Rescore every pixel after each seam | 1,116 ms |
| Rescore only the pixels beside the seam | 546 ms |

Middle of 3 Release runs on an Intel Core i7-11370H laptop, plugged in. The output matches the Python version pixel for pixel.

**Limits:** it only sees edges, not objects, so shapes like cups and faces can bend once the plain areas run out.

## Build and test

Needs CMake 3.16+ and a C++20 compiler (Visual Studio 2022 or newer, GCC or Clang).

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

## Web demo

The demo in `web/` is the same C++ compiled to WebAssembly with Emscripten. GitHub Actions builds and publishes it on every push. To build it yourself:

```
emcmake cmake -S . -B build-web
cmake --build build-web
python -m http.server -d web
```

Then open http://localhost:8000.

## Check against the Python version

Use a PNG, because JPEG decoders can differ slightly. From the [team repo](https://github.com/chloelauu/seam-carving-t29):

```
python -c "import numpy as np; from PIL import Image; from seamcarve.core import *; e=energy_map(np.array(Image.open('assets/photos/coffee.png').convert('RGB'))); print(f'total energy: {e.sum():.3f}'); print(f'best seam cost: {seam_cost(e, dp_seam(e)):.3f}')"
```

`seamcarver info` on the same file should print the same two numbers.

## Credits

Solo C++ rewrite and extension of a 6-person Python team project (CSD3131, Team 29). My part in the original: graph cut (part 2) improvements, repo setup and merges.

Based on *Seam Carving for Content-Aware Image Resizing* (Avidan and Shamir, 2007).

Tools: CMake, [stb](https://github.com/nothings/stb), [doctest](https://github.com/doctest/doctest), Emscripten, Claude.

Demo photos: rocket by SpaceX (public domain), coffee by Rachel Michetti, courtesy of Pikolo Espresso Bar (CC0).
