#include "image.h"
#include "timer.h"
#include "psnr.h"
#include <iostream>
#include <iomanip>

ImageRGB rgb_create(int w, int h) {
    ImageRGB img{};
    img.w = w;
    img.h = h;
    int sz = w * h;
    img.r = new uint8_t[sz];
    img.g = new uint8_t[sz];
    img.b = new uint8_t[sz];
    return img;
}
void rgb_free(ImageRGB &img) {
    delete[] img.r;
    delete[] img.g;
    delete[] img.b;
    img.r = img.g = img.b = nullptr;
}

ImageYUV yuv_create(int w, int h) {
    ImageYUV img{};
    img.w = w;
    img.h = h;
    int sz = w * h;
    img.y = new uint8_t[sz];
    img.u = new uint8_t[sz];
    img.v = new uint8_t[sz];
    return img;
}
void yuv_free(ImageYUV &img) {
    delete[] img.y;
    delete[] img.u;
    delete[] img.v;
    img.y = img.u = img.v = nullptr;
}

// 简化BT.601 浮点基准
void rgb2yuv_baseline(const ImageRGB &rgb, ImageYUV &yuv) {
    int n = rgb.w * rgb.h;
    for (int i = 0; i < n; ++i) {
        int r = rgb.r[i];
        int g = rgb.g[i];
        int b = rgb.b[i];

        int y = (  16 * r +  50 * g +   6 * b) / 72;
        int u = (-13 * r -  43 * g +  56 * b) / 28;
        int v = ( 56 * r -  37 * g -  19 * b) / 28;

        if (y < 0) y = 0; if (y > 255) y = 255;
        if (u < 0) u = 0; if (u > 255) u = 255;
        if (v < 0) v = 0; if (v > 255) v = 255;

        yuv.y[i] = static_cast<uint8_t>(y);
        yuv.u[i] = static_cast<uint8_t>(u);
        yuv.v[i] = static_cast<uint8_t>(v);
    }
}

void yuv2rgb_baseline(const ImageYUV &yuv, ImageRGB &rgb) {
    int n = yuv.w * yuv.h;
    for (int i = 0; i < n; ++i) {
        int y = yuv.y[i];
        int u = yuv.u[i];
        int v = yuv.v[i];

        int r = y + 1.402 * (v - 128);
        int g = y - 0.34414 * (u - 128) - 0.71414 * (v - 128);
        int b = y + 1.772 * (u - 128);

        if (r < 0) r = 0; if (r > 255) r = 255;
        if (g < 0) g = 0; if (g > 255) g = 255;
        if (b < 0) b = 0; if (b > 255) b = 255;

        rgb.r[i] = static_cast<uint8_t>(r);
        rgb.g[i] = static_cast<uint8_t>(g);
        rgb.b[i] = static_cast<uint8_t>(b);
    }
}

// 定点版本：和上面baseline完全同公式，除法替换成定点乘法+移位
void rgb2yuv_fixed(const ImageRGB &rgb, ImageYUV &yuv) {
    int n = rgb.w * rgb.h;
    const int shift = 14;
    for(int i = 0; i < n; i++){
        int r = rgb.r[i];
        int g = rgb.g[i];
        int b = rgb.b[i];

        int y = ( (16 * r + 50 * g + 6 * b) * 228 ) >> shift;
        int u = ( (-13 * r - 43 * g + 56 * b) * 585 ) >> shift;
        int v = ( (56 * r - 37 * g - 19 * b) * 585 ) >> shift;

        if(y < 0) y = 0; if(y > 255) y = 255;
        if(u < 0) u = 0; if(u > 255) u = 255;
        if(v < 0) v = 0; if(v > 255) v = 255;

        yuv.y[i] = static_cast<uint8_t>(y);
        yuv.u[i] = static_cast<uint8_t>(u);
        yuv.v[i] = static_cast<uint8_t>(v);
    }
}

void yuv2rgb_fixed(const ImageYUV &yuv, ImageRGB &rgb) {
    int n = yuv.w * yuv.h;
    const int shift = 14;
    for(int i = 0; i < n; i++){
        int y = yuv.y[i];
        int u = yuv.u[i] - 128;
        int v = yuv.v[i] - 128;

        int r = y + (( 2290 * v ) >> shift);
        int g = y - ((  562 * u + 1167 * v ) >> shift);
        int b = y + (( 2896 * u ) >> shift);

        if(r < 0) r = 0; if(r > 255) r = 255;
        if(g < 0) g = 0; if(g > 255) g = 255;
        if(b < 0) b = 0; if(b > 255) b = 255;

        rgb.r[i] = static_cast<uint8_t>(r);
        rgb.g[i] = static_cast<uint8_t>(g);
        rgb.b[i] = static_cast<uint8_t>(b);
    }
}

int main() {
    const int W = 1920;
    const int H = 1080;
    Timer t;

    ImageRGB rgb_in = rgb_create(W, H);
    // 填充随机测试数据
    for (int i = 0; i < W*H; i++) {
        rgb_in.r[i] = static_cast<uint8_t>(rand() & 0xff);
        rgb_in.g[i] = static_cast<uint8_t>(rand() & 0xff);
        rgb_in.b[i] = static_cast<uint8_t>(rand() & 0xff);
    }

    ImageYUV yuv_baseline = yuv_create(W, H);
    ImageYUV yuv_fixed   = yuv_create(W, H);

    // 基准
    t.tic();
    rgb2yuv_baseline(rgb_in, yuv_baseline);
    double t_base = t.toc();

    // 定点
    t.tic();
    rgb2yuv_fixed(rgb_in, yuv_fixed);
    double t_fixed = t.toc();

    double psnr_fixed = calc_psnr(yuv_baseline, yuv_fixed);

    std::cout << "Resolution: " << W << "x" << H << "\n";
    std::cout << "baseline  time: " << std::fixed << std::setprecision(6) << t_base << " s\n";
    std::cout << "fixed     time: " << std::fixed << std::setprecision(6) << t_fixed << " s\n";
    std::cout << "PSNR(fixed vs baseline): " << std::fixed << std::setprecision(2) << psnr_fixed << " dB\n";

    rgb_free(rgb_in);
    yuv_free(yuv_baseline);
    yuv_free(yuv_fixed);
    return 0;
}
