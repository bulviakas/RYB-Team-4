// Growing circle that falls down the screen.
// Plain Linux C: no xparameters.h, no Vitis BSP. Compile and run on the board:
//   gcc -O2 -Wall -o anim anim.c
//   sudo ./anim          (Ctrl+C to stop)

#include <fcntl.h>
#include <linux/fb.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

#define FRAMES_PER_LOOP 180   // 3 seconds at 60 fps
#define R_START 10
#define R_END   120

static struct fb_var_screeninfo vi;
static struct fb_fix_screeninfo fi;
static volatile sig_atomic_t running = 1;

static void on_sigint(int s) { (void)s; running = 0; }

// Pack r,g,b into whatever pixel layout the framebuffer uses
static uint32_t rgb(uint8_t r, uint8_t g, uint8_t b) {
    return ((uint32_t)r << vi.red.offset) |
           ((uint32_t)g << vi.green.offset) |
           ((uint32_t)b << vi.blue.offset);
}

static void fill_circle(uint32_t *buf, int stride_px, int w, int h,
                        int cx, int cy, int r, uint32_t color) {
    for (int y = cy - r; y <= cy + r; y++) {
        if (y < 0 || y >= h) continue;
        int dy = y - cy;
        for (int x = cx - r; x <= cx + r; x++) {
            if (x < 0 || x >= w) continue;
            int dx = x - cx;
            if (dx * dx + dy * dy <= r * r)
                buf[y * stride_px + x] = color;
        }
    }
}

int main(void) {
    int fd = open("/dev/fb0", O_RDWR);
    if (fd < 0) { perror("open /dev/fb0"); return 1; }

    if (ioctl(fd, FBIOGET_VSCREENINFO, &vi) || ioctl(fd, FBIOGET_FSCREENINFO, &fi)) {
        perror("ioctl");
        return 1;
    }
    if (vi.bits_per_pixel != 32) {
        fprintf(stderr, "Need a 32 bpp framebuffer, got %u\n", vi.bits_per_pixel);
        return 1;
    }

    int w = vi.xres, h = vi.yres;
    int stride_px = fi.line_length / 4;
    size_t size = (size_t)fi.line_length * vi.yres;

    uint32_t *fb = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (fb == MAP_FAILED) { perror("mmap"); return 1; }

    // Draw into a back buffer first, then copy to the screen (less flicker)
    uint32_t *back = malloc(size);
    if (!back) { perror("malloc"); return 1; }

    signal(SIGINT, on_sigint);

    uint32_t bg = rgb(0, 0, 30);
    uint32_t fg = rgb(255, 160, 0);
    struct timespec frame_time = {0, 16666667};   // ~60 fps

    int t = 0;
    while (running) {
        float p = (float)t / FRAMES_PER_LOOP;     // 0.0 -> 1.0 each loop
        int r  = R_START + (int)(p * (R_END - R_START));
        int cx = w / 2;
        int cy = (int)(p * h);                    // top -> bottom

        for (int i = 0; i < stride_px * h; i++) back[i] = bg;
        fill_circle(back, stride_px, w, h, cx, cy, r, fg);

        memcpy(fb, back, size);
        nanosleep(&frame_time, NULL);

        t = (t + 1) % FRAMES_PER_LOOP;
    }

    // Clear screen on exit
    for (size_t i = 0; i < size / 4; i++) fb[i] = 0;
    munmap(fb, size);
    free(back);
    close(fd);
    return 0;
}