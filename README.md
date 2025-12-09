# Advanced Programming Group Project

**Imperial College London**

**MSc Applied Computational Science and Engineering (ACSE)**

**Module:** Advanced Programming (2024/25)

## Project Overview

This repository contains the solution for the group project assessment of the Advanced Programming module. The goal was to design and implement a high-performance C++ image and volume processing library capable of handling large datasets (such as CT scans) and applying various transformations, filters, and projections.

The project demonstrates the application of modern C++ standards, object-oriented design patterns, memory management, and efficient algorithm implementation for scientific computing tasks. It includes a comprehensive command-line interface (CLI) for interacting with both 2D images and 3D volumetric data.

## Features

### 2D Image Processing

The application supports a wide range of filters and transformations for 2D images, utilizing a flexible filter pipeline:

- **Color Corrections:** Grayscale conversion, brightness adjustment, and histogram equalization (HSV/HSL color spaces).
- **Noise & Smoothing:** Salt-and-pepper noise generation, Box blur, Gaussian blur (separable kernel optimization), and Median filtering.
- **Edge Detection:** Implementation of Sobel, Prewitt, Scharr, and Roberts Cross operators.
- **Sharpening:** Laplacian sharpening.
- **Thresholding:** Advanced thresholding operations in specific color spaces.

### 3D Volume Processing

A key component of the project is the handling of 3D volumetric data (e.g., medical imaging stacks):

- **Data Loading:** Efficient loading of image sequences to construct 3D volume objects.
- **3D Filtering:**
  - **3D Gaussian Blur:** Optimized implementation using separable kernels to reduce computational complexity from $O(n^3)$ to $O(n)$ per voxel.
  - **3D Median Blur:** Voxel-wise median filtering for noise reduction in 3D space.
- **Projections:** Dimensionality reduction techniques to visualize 3D data in 2D:
  - Maximum Intensity Projection (MIP)
  - Minimum Intensity Projection (MinIP)
  - Average Intensity Projection (MeanAIP)
  - Median Intensity Projection (MedianAIP)
- **Slicing:** Extraction of orthogonal 2D planes (XZ, YZ) from the 3D volume at arbitrary depths.

## Technical Implementation

The solution is architected with modularity and extensibility in mind. Key architectural highlights include:

* **Object-Oriented Design:** Encapsulation of core concepts into classes (`Image`, `Volume`, `Filter`, `Projection`, `Slice`) ensures separation of concerns and clean interfaces.
* **Memory Management:** Efficient handling of large binary data buffers (especially for 3D volumes) using raw pointers and/or standard containers where appropriate to balance performance and safety.
* **Algorithm Optimization:**
  * **Separable Convolution:** The Gaussian blur implementation exploits the separability property of the Gaussian kernel, applying 1D convolutions sequentially along X, Y, (and Z for volumes) axes. This significantly improves performance compared to naive n-dimensional convolution.
* **Command Pattern:** The CLI parsing logic allows for chaining multiple operations in a single execution (e.g., applying noise, then blurring, then thresholding).
* **External Libraries:** Minimal dependencies, utilizing `stb_image` for lightweight image I/O, keeping the core processing logic custom-written.

## Installation and Build

The project uses CMake for cross-platform build configuration.

### Prerequisites

- C++17 compliant compiler (GCC, Clang, or MSVC)
- CMake (3.10 or higher)
- Git

### Build Steps

1. **Clone the repository:**

   ```bash
   git clone https://github.com/ese-ada-lovelace-2024/advanced-programming-group-vincenty.git
   cd advanced-programming-group-vincenty
   ```
2. **Configure and Build:**

   ```bash
   mkdir build && cd build
   cmake ..
   cmake --build .
   ```
3. **Run Tests:**

   ```bash
   ctest
   ```

## Usage

The application is run via the command line with the `./APImageFilters` executable.

### 2D Image Example

Apply a Gaussian blur and then edge detection:

```bash
./APImageFilters -i input.png -r Gaussian 5 2.0 --edge Sobel output.png
```

### 3D Volume Example

Load a volume, apply a 3D Median blur, and generate a Maximum Intensity Projection (MIP):

```bash
./APImageFilters -d /path/to/volume/ -r Median 3 -p MIP output_projection.png
```

## Testing

A comprehensive test suite was developed to validate the correctness of filters and volume operations. The project uses `CTest` for automated testing, ensuring regression testing capability during development.

## Documentation

The codebase is documented using Doxygen. To generate the HTML documentation locally:

```bash
doxygen Doxyfile
```

Open `html/index.html` in your browser to view the full API documentation.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

*Developed by Group Vincenty*
