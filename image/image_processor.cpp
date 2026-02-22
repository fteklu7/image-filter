#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 2048
#define MAX_HEIGHT 2048

// Function to read raw image file
int readRawImage(const char* filename, unsigned char image[][MAX_WIDTH], int* width, int* height) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        printf("Error: Cannot open file %s\n", filename);
        return 0;
    }
    
    // Read width and height (assuming they are stored at the beginning)
    // For this example, we'll use fixed dimensions - adjust as needed
    *width = 750;  // Adjust based on your image
    *height = 500;  // Adjust based on your image
    
    // Read image data
    for (int i = 0; i < *height; i++) {
        size_t bytesRead = fread(image[i], sizeof(unsigned char), *width, fp);
        if (bytesRead != *width) {
            printf("Error reading image data at row %d\n", i);
            fclose(fp);
            return 0;
        }
    }
    
    fclose(fp);
    return 1;
}

// Function to write raw image file
int writeRawImage(const char* filename, unsigned char image[][MAX_WIDTH], int width, int height) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: Cannot create file %s\n", filename);
        return 0;
    }
    
    // Write image data
    for (int i = 0; i < height; i++) {
        size_t bytesWritten = fwrite(image[i], sizeof(unsigned char), width, fp);
        if (bytesWritten != width) {
            printf("Error writing image data at row %d\n", i);
            fclose(fp);
            return 0;
        }
    }
    
    fclose(fp);
    return 1;
}

// Transformation 1: Reverse intensity (negative image)
void reverseIntensity(unsigned char input[][MAX_WIDTH], unsigned char output[][MAX_WIDTH], 
                      int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            output[y][x] = 255 - input[y][x];
        }
    }
}

// Transformation 2: Add 20 to every pixel
void addConstant20(unsigned char input[][MAX_WIDTH], unsigned char output[][MAX_WIDTH], 
                   int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int newVal = input[y][x] + 20;
            // Clamp to valid range [0, 255]
            output[y][x] = (newVal > 255) ? 255 : newVal;
        }
    }
}

// Transformation 3: Add 100 to every pixel
void addConstant100(unsigned char input[][MAX_WIDTH], unsigned char output[][MAX_WIDTH], 
                    int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int newVal = input[y][x] + 100;
            // Clamp to valid range [0, 255]
            output[y][x] = (newVal > 255) ? 255 : newVal;
        }
    }
}

int main(int argc, char* argv[]) {
    // Allocate memory for images
    static unsigned char inputImage[MAX_HEIGHT][MAX_WIDTH];
    static unsigned char outputImage[MAX_HEIGHT][MAX_WIDTH];
    
    int width, height;
    
    // Input filename
    const char* inputFile = "unesco-1.raw";
    if (argc > 1) {
        inputFile = argv[1];
    }
    
    printf("Image Processing Program\n");
    printf("========================\n\n");
    
    // Read input image
    printf("Reading input image: %s\n", inputFile);
    if (!readRawImage(inputFile, inputImage, &width, &height)) {
        printf("Failed to read input image!\n");
        return 1;
    }
    printf("Image dimensions: %d x %d\n\n", width, height);
    
    // Transformation 1: Reverse intensity
    printf("Applying transformation 1: Reverse intensity (255 - f(x,y))\n");
    reverseIntensity(inputImage, outputImage, width, height);
    if (writeRawImage("output_reverse.raw", outputImage, width, height)) {
        printf("Output saved: output_reverse.raw\n");
    }
    
    // Transformation 2: Add 20
    printf("\nApplying transformation 2: Add 20 to every pixel\n");
    addConstant20(inputImage, outputImage, width, height);
    if (writeRawImage("output_add20.raw", outputImage, width, height)) {
        printf("Output saved: output_add20.raw\n");
    }
    
    // Transformation 3: Add 100
    printf("\nApplying transformation 3: Add 100 to every pixel\n");
    addConstant100(inputImage, outputImage, width, height);
    if (writeRawImage("output_add100.raw", outputImage, width, height)) {
        printf("Output saved: output_add100.raw\n");
    }
    
    printf("\nProcessing complete!\n");
    printf("Convert .raw files to JPEG using Adobe Photoshop or ImageMagick\n");
    
    return 0;
}
