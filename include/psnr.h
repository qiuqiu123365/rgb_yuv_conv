#ifndef PSNR_H
#define PSNR_H

#include "image.h"
#include <cmath>
#include <cstdint>

inline double calc_psnr(const ImageYUV &ref, const ImageYUV &test) {
    if(ref.w != test.w || ref.h != test.h) return 0.0;
    int n = ref.w * ref.h;
    uint64_t mse_y = 0, mse_u = 0, mse_v = 0;
    for(int i = 0; i < n; i++){
        int dy = ref.y[i] - test.y[i];
        int du = ref.u[i] - test.u[i];
        int dv = ref.v[i] - test.v[i];
        mse_y += (uint64_t)dy*dy;
        mse_u += (uint64_t)du*du;
        mse_v += (uint64_t)dv*dv;
    }
    double my = 1.0 * mse_y / n;
    double mu = 1.0 * mse_u / n;
    double mv = 1.0 * mse_v / n;
    double mse = (my + mu + mv)/3.0;
    if(mse < 1e-9) return 99.0;
    return 10 * log10(255.0*255.0 / mse);
}

#endif
