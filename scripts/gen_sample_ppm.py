#!/usr/bin/env python3
import sys
import os

def write_ppm(path, w, h):
    with open(path, "w") as f:
        f.write(f"P3\n{w} {h}\n255\n")
        for y in range(h):
            for x in range(w):
                r = x % 256
                g = y % 256
                b = (x+y) % 256
                f.write(f"{r} {g} {b} ")
            f.write("\n")

if __name__ == "__main__":
    if len(sys.argv) < 4:
        write_ppm("tests/data/sample.ppm", 256,256)
    else:
        w=int(sys.argv[1])
        h=int(sys.argv[2])
        write_ppm(sys.argv[3],w,h)

