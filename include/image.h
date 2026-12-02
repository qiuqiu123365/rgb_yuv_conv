#ifndef IMAGE_H
#define IMAGE_H

#include <cstdint>
#include <cstdlib>
#include <cstring>

struct ImageRGB {
    int w, h;
    uint8_t *r, *g, *b;
};

struct ImageYUV {
    int w, h;
    uint8_t *y, *u, *v;
};

// 创建、释放图像
ImageRGB rgb_create(int w, int h);
void rgb_free(ImageRGB &img);

ImageYUV yuv_create(int w, int h);
void yuv_free(ImageYUV &img);

// 基准转换公式 BT.601
void rgb2yuv_baseline(const ImageRGB &rgb, ImageYUV &yuv);
void yuv2rgb_baseline(const ImageYUV &yuv, ImageRGB &rgb);

#endif

// 定点整数版本 BT.601，无浮点运算
void rgb2yuv_fixed(const ImageRGB &rgb, ImageYUV &yuv);
void yuv2rgb_fixed(const ImageYUV &yuv, ImageRGB &rgb);
