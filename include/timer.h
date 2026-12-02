#ifndef TIMER_H
#define TIMER_H

#include <chrono>

struct Timer {
    using Clock = std::chrono::high_resolution_clock;
    std::chrono::time_point<Clock> start;

    void tic() {
        start = Clock::now();
    }
    double toc() {
        auto end = Clock::now();
        auto dur = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        return dur.count() / 1e9;
    }
};

#endif
