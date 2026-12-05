# Svitava

Svitava is a small fractal renderer and image-processing toolkit written in C.
The implementation is organized mainly in a single source file and is under
development.

## Features

* Fractal rendering: Mandelbrot and Julia sets, cubic and quartic variants, and
  several Barnsley fractals.
* Image operations: grayscale, RGB, and RGBA buffers; pixel access; and line
  drawing, including antialiasing.
* Image filters: smoothing, sharpening, edge detection, and Sobel operators.
* Image composition: blending and horizontal, vertical, and checkerboard
  interlacing.
* File support: BMP import; ASCII and binary PPM, BMP, and TGA export; and optional
  PNG export when compiled with `SUPPORT_PNG` and linked against libpng.
* Parallel rendering: a batch function renders predefined images using POSIX
  threads.

## Project layout

| File        | Purpose                                                      |
|-------------|--------------------------------------------------------------|
| `svitava.c` | Image toolkit, fractal renderers, and executable entry point |
| `test.c`    | Assertion-based tests for image operations and filters       |
| `Makefile`  | Build, test, and coverage targets                            |

## Build and run

The default build uses GCC and requires POSIX thread support.

```sh
make
./svitava
```

The current executable reads `mandelbrot.bmp` from the working directory and
writes it back as `mandelbrot2.bmp`. It expects the input image to exist.

The `render_all_fractals()` function can generate a predefined batch of fractal
images and test patterns as 512 × 512 BMP files. Its call in `main()` is currently
commented out. The command-line parsing prototype in `opt.c` is not integrated
into the main executable.

## Rasterization pipeline modules

* Renderers
* Rasterizer
* Z-bitmap blender
* Colorizer
* Pixmap blender
* Exporter

### Renderers

* render_test_rgb_image
* render_test_palette_image
* render_mandelbrot
* render_julia
* render_mandelbrot_3
* render_julia_3
* render_mandelbrot_4
* render_julia_4
* render_barnsley_m1
* render_barnsley_j1
* render_barnsley_m2
* render_barnsley_j2
* render_barnsley_m3
* render_barnsley_j3
* render_magnet_m1
* render_magnet_j1
* render_magnet_m2
* render_magnet_j2
* render_phoenix_m
* render_phoenix_j
* render_mandelbrot_lambda

### Rasterizer

#### Supported operations



### Z-bitmap blender

#### Supported operations



### Colorizer

#### Supported operations



### Pixel blender

#### Supported operations



### Exporter

#### Supported operations

* Export to ASCII variant of PGM format
* Export to binary variant of PGM format
* Export to ASCII variant of PPM format
* Export to binary variant of PPM format
* Export to BMP format
* Export to TGA format
* Export to PNG format (if linked against libpng library, optional)
* Export to JPEG format (if linked against libjpeg library, optional)


## Command line options

### Basic options

### Options that affect rasterization pipeline


## Fractal formula file format

## Rendering pipeline controling file format

## Format of Z-bitmap based files


## Compiling Svitava

### Requirements

### Optional requirements

### Makefile usage

### Known issues

## Tests and coverage

Build and run the assertion-based test suite with:

```sh
make test
./test
```

The test executable is built with GCC coverage instrumentation. To generate an
HTML coverage report with gcovr installed, run:

```sh
make coverage.html
```

## Development status

The image operations and fractal renderers are implemented, while the richer
command-line interface and configurable rendering pipeline remain unfinished.
The earlier project outline also describes future documentation for fractal
formula files, pipeline control files, and Z-bitmap files.

## License

Eclipse Public License v1.0.

