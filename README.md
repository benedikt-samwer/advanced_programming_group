# Advanced Programming Image Filters Project: Vicenty Group

This project is an advanced C++ application that applies a variety of image filters, projections, and slices to both 2D images and 3D data volumes. Developed as part of our Advanced Programming course, the project showcases object-oriented design, efficient image processing algorithms, and a custom testing framework—all implemented using C++.

## Classes Overview

### 1. `image.h`
Provides a class to represent and manipulate a 2D image in memory.

- **`class Image`**  
  - Constructors to initialize from raw data or copy from another `Image`.
  - Manages its own data (`unsigned char*`) and stores width, height, and channel count.
  - Getter methods provide access to the underlying data and dimensions.
  - Includes static methods for **RGB ↔ HSV** and **RGB ↔ HSL** color space conversions.
  - Has `toHSV()`, `fromHSV()`, `toHSL()`, and `fromHSL()` methods for convenient image transformations.

### 2. `filter.h`

- **`class EdgeDetectionFilter`**: Supports edge detection using multiple methods (Sobel, Prewitt, Scharr, RobertsCross).

- **`class Filter`**: Encapsulates an `Image` and provides general 2D image filters and transformations.
    - **Grayscale** and **Brightness** adjustments
    - **Histogram Equalization** for contrast enhancement
    - **Thresholding** (with an optional color space conversion to HSV)
    - **Noise addition** (Salt & Pepper)
    - **Blur operations** (Box, Gaussian, Median)
    - **Sharpening**
    - **Edge detection** shortcuts (Sobel, Prewitt, Scharr, RobertsCross)

### 3. `filter3d.h`

- **`class Filter3D`**: Applies blur algorithm sto the 3D `Volume` and saves results to the specified directory.
    - `applyMedianBlur(Volume& volume, int kernelSize, const std::string& outputDirectory)`
    - `applyGaussianBlur(Volume& volume, int kernelSize, double sigma, const std::string& outputDirectory)`

### 4. `projection.h`

- **`class Projection`**: compute a 2D `Image` by projecting 3D volume data along one axis using different statistical measures (max, min, average, median).
    - `maximumIntensityProjection(...)`
    - `minimumIntensityProjection(...)`
    - `averageIntensityProjection(...)`
    - `medianIntensityProjection(...)`

### 5. `slice.h`

- **`class Slice`**: Facilitates quick slicing through a volume along different axes.
    - `xzSlice(...)`: Returns an `Image` corresponding to the XZ plane at a specified `y` index.
    - `yzSlice(...)`: Returns an `Image` corresponding to the YZ plane at a specified `x` index.

## Installation instructions

### MacOS or Linux

First, clone the repository:

```bash
git clone https://github.com/ese-ada-lovelace-2024/advanced-programming-group-vincenty.git
cd advanced-programming-group-vincenty
```

Install cmake and a C++ compiler if you don't already have them. On MacOS, you can install them with Homebrew:

```bash
brew install cmake
brew install gcc
```

Then, create a build directory and run cmake:

```bash
cmake -S . -B build
```

Finally, compile the project:

```bash
cmake --build build
```

Then to test you implementation go to
cd build

and then run
ctest

### Windows with MSVC

If you don't already have them installed on Windows (not WSL), you will need to install CMake and git. You can download CMake from [here](https://cmake.org/download/) and git from [here](https://git-scm.com/download/win).

First, in Windows Powershell, clone the repository:

```pwsh
git clone https://github.com/ese-ada-lovelace-2024/advanced-programming-group-vincenty.git
cd advanced-programming-group-vincenty
```

Then, create a build directory and run cmake:

```pwsh
cmake -S . -B build -G "Visual Studio 17 2022"
```

Replace "Visual Studio 17 2022" with the appropriate version if you are using a different version of Visual Studio.

Open the generated solution file (.sln) in Visual Studio:

```pwsh
start build\APImageFilters.sln
```

Finally, compile the project in Visual Studio.

## Usage instructions

The program should be called with command line options. These are explained in the [Command line options](command_line_options.md) file.

## Testing framework

The tests are implemented in a different folder and the executable appear in a in the build folder after it is run.
