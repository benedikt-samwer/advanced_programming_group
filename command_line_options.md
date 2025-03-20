# Command line options

Our program accepts the command line options detailed below. The first option should always be `-i <input_image>` or `-d <data_volume>` to specify whether the program is going to be processing an image or volume, and to specify where to find the input. The last option should be the output image name. The program will then process the input image or volume according to the options provided, and save the output image to the specified location.

Each option (other than the -i/-d flags and the output name) can use either the long or short flag format: e.g. `--greyscale` or `-g`.

## Image Processing Options

- Input Image: `-i <input_image>`
- Output Image: `<output_image>` (must have extension .png)

### Filters
- Greyscale: `--greyscale` or `-g`
- Brightness: `--brightness <value>` or `-b <value>` (e.g. 120, -200)
- Histogram Equalisation: `--histogram <type>` or `-h <type>` (e.g., HSV, HSL)
- Blur: `--blur <type> <size> [<stdev>]` or `-r <type> <size> [<stdev>]` (e.g., Gaussian 5 2.0, Box 7, Median 3; note `<stdev>` is only required for Gaussian)
- Edge Detection: `--edge <type>` or `-e <type>` (e.g., Sobel, Prewitt, Scharr, RobertsCross)
- Laplacian Sharpening: `--sharpen` or `-p`
- Salt and Pepper Noise: `--saltpepper <amount>` or `-n <amount>`
- Threshold: `--threshold <value> <type>` or `-t <value> <type>` (e.g., 128 HSV, 64 HSL)

You can specify one or multiple filters, by chaining the options together (e.g. `-g -r Median 3` will convert to greyscale and then apply a median blur filter).

## Volume Processing Options

- Input Volume: `-d <data_volume>`
- Output Image: `<output_image>` (must have extension .png)

### Volume Reading
- First Index: `--first <index>` or `-f <index>`
- Last Index: `--last <index>` or `-l <index>`

If first and last index are not defined, all images in volume should be read.

### Volume Blur Filter
- Blur: `--blur <type> <size> [<stdev>]` or `-r <type> <size> [<stdev>]` (e.g., `Gaussian 3 2.0, Median 3`; note `<stdev>` is only required for Gaussian)

The blur filter is optional in volume processing; if it is spcified, the subsequent slice or projection will be applied to the blurred volume, otherwise it will be applied to the original volume.

### Volume Processing Options
- Slice: `--slice <plane> <constant>` or `-s <plane> <constant>` (e.g., `XZ 16`, `YZ 16`)
- Projection: `--projection <type>` or `-p <type>` (e.g., MIP, MinIP, meanAIP, medianAIP)

## Example Commands

- Brightness: `./APImageFilters -i small.png -b 100 output.png`
- Greyscale: `./APImageFilters -i small.png -g output.png`
- Histogram Equalisation: `./APImageFilters -i small.png -h HSV output.png`
- Blur (Gaussian): `./APImageFilters -i small.png -r Gaussian 5 2.0 output.png`
- Edge Detection (Sobel): `./APImageFilters -i small.png --edge Sobel output.png`
- Laplacian Sharpening: `./APImageFilters -i small.png --sharpen output.png`
- Salt and Pepper Noise: `./APImageFilters -i small.png --saltpepper 5 output.png`
- Threshold: `./APImageFilters -i small.png --threshold 128 HSV output.png`
- Gaussian Blur: `./APImageFilters -d ../Scans/TestVolume/vol -s XZ 16 -r Gaussian 3 2.0 output.png`
- Median Blur: `./APImageFilters -d ../Scans/TestVolume/vol -s XZ 16 -r Median 3 output.png`
- Volume Slice (XZ): `./APImageFilters -d ../Scans/TestVolume/vol -s XZ 16 output.png`
- Volume Projection (MIP): `./APImageFilters -d ../Scans/TestVolume/vol -p MIP output.png`