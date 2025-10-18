#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <iostream>
#include <fstream>
#include <complex>
#include <vector>

// Image dimensions
const int WIDTH = 800;
const int HEIGHT = 600;

// Max iterations for the Mandelbrot algorithm
const int MAX_ITER = 500;


//Two things possible from the mandelbrot formula
//-> The sequence stays bounded(doesn't blow up) - the point belongs to the mandelbrot set.
//-> The sequence diverges(goes beyond |z| > 2) - the point escapes and we record how quickly it escaped (number of iterations). Escape speed determines pixel color.
int mandelbrot(double c_real, double c_imag) {
    //std::complex<double> c(real, imag);
    //std::complex<double> z(0.0, 0.0);

    //starting from z=0+0i
    double z_real = 0.0;
    double z_imag = 0.0;

    int iter = 0;
    while(iter < MAX_ITER){
        double z_real2 = z_real * z_real;
        double z_imag2 = z_imag * z_imag;

        //escape usin squared magnitude
        if(z_real2 + z_imag2 > 4.0) break;

        double temp = z_real2 - z_imag2 + c_real;  // new real part
        z_imag = 2.0 * z_real * z_imag + c_imag;   // new imaginary part
        z_real = temp;                             // assign the new real part  

        iter++;
    }
    return iter;
}

// ------------------------------------------------------
// Color mapping function - trying out different patterns
// ------------------------------------------------------

void getColor(int iter, int max_iter, unsigned char& r, unsigned char& g, unsigned char& b){
    // Using sqrt - this gives a better feel to the gradient
    //double t = sqrt((double) iter / max_iter); // normalized iteration count [0, 1]

    //Using logarithmic scaling for more detailed grading of the low iteration count regions.
    double t = log((double)iter+1) / log((double)max_iter+1);
    // Pattern 1: Simple grayscale
    r = g = b = 255 * t;
}

int main() {
    // Define the region of the complex plane we want to render
    double real_min = -2.0, real_max = 1.0;
    double imag_min = -1.0, imag_max = 1.0;

    //std::ofstream image("mandelbrot.ppm");
    //image << "P3\n" << WIDTH << " " << HEIGHT << "\n255\n";

    // Flattening a 2D array into a 1d array.
    // Each pixel is represented by 3 bytes (R, G, B). Each row has WIDTH*3 bytes.
    // We use unsigned char to ensure that each pixel uses only 3 bytes, and correctly matched 8-bit RGB. If we had int, it would instead use 12 bytes per pixel, 4 times the memory!
    std::vector<unsigned char> image(WIDTH * HEIGHT * 3);
    int origin_x = (int)((0.0 - real_min) / (real_max - real_min)*WIDTH);   
    int origin_y = (int)((0.0 - imag_min) / (imag_max - imag_min)*HEIGHT); 

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Map pixel to complex plane
            double real = real_min + (x / (double)WIDTH) * (real_max - real_min);
            double imag = imag_min + (y / (double)HEIGHT) * (imag_max - imag_min);

            int iter = mandelbrot(real, imag);

            unsigned char r, g, b;

                // Map iteration count to color (simple gradient)
            if(x == origin_x && y == origin_y){
                r=255;
                g=0;
                b=0;
            }else{
                // call the color mapping function
                getColor(iter, MAX_ITER, r, g, b);
            }

            // suppose to find pixel (2, 1) -> we skip one full row, and move 2 pixels further. So pixel index is 6, but in byte terms (6*3) - buffer[18] is the R for this pixel.
            
            // This mapping logic is used everywhere, from rendering, simulations, game engines to scientific visualizatoins, gpu compute shaders and ray tracing.

            // This block of code is basically flattening the 2D image array into a 1D array.
            int index = (y*WIDTH+x) * 3;
            image[index + 0] = r;
            image[index + 1] = g;
            image[index + 2] = b;

            //image << r << " " << g << " " << b << " ";
        }
        //image << "\n";
    }

    //image.close();
    // Writing the result to a PNG file.
    stbi_write_png("Mandelbrot_Set_Custom_Complex.png", WIDTH, HEIGHT, 3, image.data(), WIDTH*3);
    std::cout << "Mandelbrot PNG image generated: Mandelbrot_Set_Custom_Complex.png" << std::endl;
    //stbi_write_image("mandelbrot.png", WIDTH, HEIGHT, 3, image.data(), width*3);
    return 0;
}

