#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <linux/fb.h>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <opencv2/opencv.hpp>

#define X_RES 704
#define Y_RES 576

using namespace cv;

// Function to convert OpenCV Mat to framebuffer format
static void matToFramebuffer(const Mat& image, void* fbptr, const fb_var_screeninfo& vinfo, const fb_fix_screeninfo& finfo) {
    uint32_t bytes_per_pixel = vinfo.bits_per_pixel / 8;
    
    for (int y = 0; y < image.rows && y < (int)vinfo.yres; y++) {
        uint8_t* row = (uint8_t*)fbptr + (y + vinfo.yoffset) * finfo.line_length;
        for (int x = 0; x < image.cols && x < (int)vinfo.xres; x++) {
            uint8_t* pixel = row + (x + vinfo.xoffset) * bytes_per_pixel;
            Vec3b color = image.at<Vec3b>(y, x);
            
            // Convert BGR to RGB and pack according to framebuffer format
            uint32_t r = color[2]; // OpenCV is BGR
            uint32_t g = color[1];
            uint32_t b = color[0];
            
            uint32_t pixel_value = 0;
            pixel_value |= ((r >> (8 - vinfo.red.length)) << vinfo.red.offset);
            pixel_value |= ((g >> (8 - vinfo.green.length)) << vinfo.green.offset);
            pixel_value |= ((b >> (8 - vinfo.blue.length)) << vinfo.blue.offset);
            
            if (bytes_per_pixel == 4) {
                *((uint32_t*)pixel) = pixel_value;
            } else if (bytes_per_pixel == 2) {
                *((uint16_t*)pixel) = (uint16_t)(pixel_value & 0xFFFF);
            } else if (bytes_per_pixel == 3) {
                // Write 3 bytes in correct order
                memcpy(pixel, &pixel_value, 3);
            }
        }
    }
}

int main() {
    // Create a black canvas (480p resolution)
	Mat canvas(Y_RES, X_RES, CV_8UC3, Scalar(166, 236, 255));
	
    
    // Draw some shapes
	ellipse(canvas, Point(X_RES/2, 240), Size(240,140), 0, 0, 360, Scalar(255, 255, 255), -1, 8, 0 ); //White circle
    circle(canvas, Point(X_RES/2, 240), 100, Scalar(176, 112, 44), -1);  // Blue circle
	circle(canvas, Point(X_RES/2, 240), 40, Scalar(0, 0, 0), -1);  // Black circle
    
    // Draw some text
    putText(canvas, "DreamEye", Point(240, 480), FONT_HERSHEY_SIMPLEX, 1.4, Scalar(130, 130, 130), 2);

    // Open framebuffer
    const char *fbpath = "/dev/fb0";
    int fbfd = open(fbpath, O_RDWR);
    if (fbfd < 0) {
        std::perror("open /dev/fb0");
        return 1;
    }

    struct fb_var_screeninfo vinfo;
    struct fb_fix_screeninfo finfo;

    if (ioctl(fbfd, FBIOGET_FSCREENINFO, &finfo) == -1) {
        std::perror("ioctl FBIOGET_FSCREENINFO");
        close(fbfd);
        return 1;
    }
    if (ioctl(fbfd, FBIOGET_VSCREENINFO, &vinfo) == -1) {
        std::perror("ioctl FBIOGET_VSCREENINFO");
        close(fbfd);
        return 1;
    }

    // Compute the screen size in bytes
    long screensize = (long)finfo.line_length * (long)vinfo.yres;
    if (screensize <= 0) {
        std::cerr << "Invalid screensize: " << screensize << std::endl;
        close(fbfd);
        return 1;
    }

    void *fbptr = mmap(nullptr, screensize, PROT_READ | PROT_WRITE, MAP_SHARED, fbfd, 0);
    if (fbptr == MAP_FAILED) {
        std::perror("mmap");
        close(fbfd);
        return 1;
    }

    // Write the OpenCV Mat to framebuffer
    matToFramebuffer(canvas, fbptr, vinfo, finfo);

    // Sync to framebuffer and cleanup
    msync(fbptr, screensize, MS_SYNC);
    munmap(fbptr, screensize);
    close(fbfd);

    std::cout << "Drew shapes and wrote to framebuffer" << std::endl;
    return 0;

}

// int paint_green()
// {
// 	const char *fbpath = "/dev/fb0";
// 	int fbfd = open(fbpath, O_RDWR);
// 	if (fbfd < 0) {
// 		std::perror("open /dev/fb0");
// 		return 1;
// 	}

// 	struct fb_var_screeninfo vinfo;
// 	struct fb_fix_screeninfo finfo;

// 	if (ioctl(fbfd, FBIOGET_FSCREENINFO, &finfo) == -1) {
// 		std::perror("ioctl FBIOGET_FSCREENINFO");
// 		close(fbfd);
// 		return 1;
// 	}
// 	if (ioctl(fbfd, FBIOGET_VSCREENINFO, &vinfo) == -1) {
// 		std::perror("ioctl FBIOGET_VSCREENINFO");
// 		close(fbfd);
// 		return 1;
// 	}

// 	// Compute the screen size in bytes
// 	long screensize = (long)finfo.line_length * (long)vinfo.yres;
// 	if (screensize <= 0) {
// 		std::cerr << "Invalid screensize: " << screensize << std::endl;
// 		close(fbfd);
// 		return 1;
// 	}

// 	void *fbptr = mmap(nullptr, screensize, PROT_READ | PROT_WRITE, MAP_SHARED, fbfd, 0);
// 	if (fbptr == MAP_FAILED) {
// 		std::perror("mmap");
// 		close(fbfd);
// 		return 1;
// 	}

// 	const uint32_t bytes_per_pixel = vinfo.bits_per_pixel / 8;

// 	// Green value we want (0-255)
// 	const uint32_t green_value = 255;

// 	// Build a 32-bit pixel value using the offsets/lengths from vinfo
// 	uint32_t pixel32 = 0;
// 	pixel32 |= fit_channel(green_value, vinfo.green.length, vinfo.green.offset);
// 	// keep red and blue zero

// 	// Fill the framebuffer with green
// 	for (uint32_t y = 0; y < (uint32_t)vinfo.yres; ++y) {
// 		uint8_t *row = reinterpret_cast<uint8_t*>(fbptr) + (y + vinfo.yoffset) * finfo.line_length;
// 		for (uint32_t x = 0; x < (uint32_t)vinfo.xres; ++x) {
// 			uint8_t *pixel = row + (x + vinfo.xoffset) * bytes_per_pixel;

// 			if (bytes_per_pixel == 4) {
// 				// Native 32-bit write
// 				*((uint32_t*)pixel) = pixel32;
// 			} else if (bytes_per_pixel == 2) {
// 				// 16-bit modes (likely RGB565 or similar) - construct via channels
// 				uint32_t p16 = 0;
// 				p16 |= fit_channel(green_value, vinfo.green.length, vinfo.green.offset);
// 				p16 |= fit_channel(0, vinfo.red.length, vinfo.red.offset);
// 				p16 |= fit_channel(0, vinfo.blue.length, vinfo.blue.offset);
// 				// p16 may be up to 32-bit; write lower 16 bits
// 				uint16_t val16 = static_cast<uint16_t>(p16 & 0xFFFF);
// 				*((uint16_t*)pixel) = val16;
// 			} else if (bytes_per_pixel == 3) {
// 				// 24-bit: write lower 3 bytes of pixel32 (endian-aware)
// 				uint32_t p = pixel32;
// 				// memcpy only 3 bytes
// 				std::memcpy(pixel, &p, 3);
// 			} else {
// 				// Fallback: write zero or attempt a memcpy of min(bytes_per_pixel,4)
// 				uint32_t p = pixel32;
// 				std::memcpy(pixel, &p, std::min<size_t>(bytes_per_pixel, sizeof(p)));
// 			}
// 		}
// 	}

// 	// Sync to framebuffer and cleanup
// 	msync(fbptr, screensize, MS_SYNC);
// 	munmap(fbptr, screensize);
// 	close(fbfd);

// 	std::cout << "Framebuffer painted green (attempted)." << std::endl;
// 	return 0;
// }
