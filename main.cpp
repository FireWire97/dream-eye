#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <linux/fb.h>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <math.h>
#include <opencv2/opencv.hpp>
#include <algorithm> // For std::min and std::max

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

// int paint_triade(Point center, int size, int angle, Color color)
// {
// 	line(canvas, Point(500, 400), Point(550, 450), Scalar(230, 20, 130), 2);
// 	line(canvas, Point(550, 450), Point(600, 400), Scalar(230, 20, 130), 2);
// 	line(canvas, Point(550, 450), Point(550, 520), Scalar(230, 20, 130), 2);
// 	return 0;
// }

int main() {
    // Create a background

    // Yellow Background
	// Mat canvas(Y_RES, X_RES, CV_8UC3, Scalar(166, 236, 255));

    // Black Background
	Mat canvas(Y_RES, X_RES, CV_8UC3, Scalar(0, 0, 0));
	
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
	
	/*
	int counter = 0;
	int alpha = 0;
	int alpha_x = 0;
	int alpha_y = 0;
	
	while(counter < 1000)
	{
		// alpha = (counter / 10) % 360;
		alpha = counter * 3;
		alpha_x = 50 * std::sin(alpha / (180.0 * CV_PI));
		alpha_y = 50 * std::cos(alpha / (180.0 * CV_PI));
		std::cout << "Alpha: " <<  alpha << " Alpha_x: " << alpha_x << " Alpha_y: " << alpha_y << std::endl;
		
		
		// Draw some shapes
		ellipse(canvas, Point(X_RES/2, 240), Size(240,140), 0, 0, 360, Scalar(255, 255, 255), -1, 8, 0 ); //White circle
		circle(canvas, Point(X_RES/2, 240), 100, Scalar(176, 112, 44), -1);  // Blue circle
		circle(canvas, Point(X_RES/2, 240), 40, Scalar(0, 0, 0), -1);  // Black circle
		
		line(canvas, 
		Point(150, 500), 
		Point(150 + alpha_x, 500 + alpha_y), 
		Scalar(230, 20, 130), 2);
		
		
		line(canvas, Point(500, 400), Point(550, 450), Scalar(230, 20, 130), 2);
		line(canvas, Point(550, 450), Point(600, 400), Scalar(230, 20, 130), 2);
		line(canvas, Point(550, 450), Point(550, 520), Scalar(230, 20, 130), 2);
		
		// line(canvas, Point(0, 0), Point(counter/2, counter/2), Scalar(230, 20, 130), 2);
		
		
		// Draw some text
		putText(canvas, "DreamEye", Point(240, 480), FONT_HERSHEY_SIMPLEX, 1.4, Scalar(130, 130, 130), 2);
		
		// Write the OpenCV Mat to framebuffer
		matToFramebuffer(canvas, fbptr, vinfo, finfo);
		counter++;
		
		usleep(33 * 1000);
	}
	*/
	
	// Draw some shapes
	ellipse(canvas, Point(X_RES/2, 240), Size(240,140), 0, 0, 360, Scalar(255, 255, 255), -1, 8, 0 ); //White circle
	circle(canvas, Point(X_RES/2, 240), 100, Scalar(176, 112, 44), -1);  // Blue circle
	circle(canvas, Point(X_RES/2, 240), 40, Scalar(0, 0, 0), -1);  // Black circle
	
	// Draw some text
	putText(canvas, "DreamEye", Point(242, 482), FONT_HERSHEY_SIMPLEX, 1.4, Scalar(230, 230, 230), 2);
	putText(canvas, "DreamEye", Point(240, 480), FONT_HERSHEY_SIMPLEX, 1.4, Scalar(130, 130, 130), 2);
	
	// Try to load 'lustriko.jpeg' from the project root and center it on the canvas if present
    Mat lustriko = imread("/home/avbox/lastriko.jpeg", IMREAD_COLOR);
    if (!lustriko.empty()) {
        double sx = static_cast<double>(canvas.cols) / static_cast<double>(lustriko.cols);
        double sy = static_cast<double>(canvas.rows) / static_cast<double>(lustriko.rows);
        double scale = std::min(sx, sy);
        int newW = std::max(1, static_cast<int>(lustriko.cols * scale));
        int newH = std::max(1, static_cast<int>(lustriko.rows * scale));
        Mat img_resized;
        resize(lustriko, img_resized, Size(newW, newH));
        int x = (canvas.cols - newW) / 2;
        int y = (canvas.rows - newH) / 2;
        x = std::max(0, std::min(x, canvas.cols - newW));
        y = std::max(0, std::min(y, canvas.rows - newH));
        img_resized.copyTo(canvas(Rect(x, y, newW, newH)));
        std::cout << "Loaded 'lastriko.jpeg' and placed it on canvas (" << newW << "x" << newH << ")\n";
    } else {
        std::cerr << "Warning: 'lastriko.jpeg' not found in project root — continuing without background image.\n";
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
