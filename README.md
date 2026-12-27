# SIMD Image Lab

A small C++ project comparing scalar and SIMD grayscale conversion with [Google Highway](https://github.com/google/highway). Both programs load `images/natural.jpg`, convert it to grayscale, and save a PNG.

## Build and run

Requires a C++17 compiler and Google Highway (`libhwy`), discoverable through `pkg-config`.

Put the input image at `images/natural.jpg` before running either program. Create the
`images` folder first if it does not exist:

```sh
mkdir -p images
# Copy your image to images/natural.jpg
```

```sh
make 
make run-scalar
make run-highway
```

The scalar version writes `images/grayscale_scalar.png`; the Highway version writes `images/grayscale_highway.png` and reports the best of 50 conversion timings.

Run `make clean` to remove the executables and generated images.

## Credits

Image loading and PNG writing use [stb_image and stb_image_write](https://github.com/nothings/stb) by Sean Barrett and contributors.
