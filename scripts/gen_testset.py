from PIL import Image
import os
import random

out_dir = "./tests/data"
os.makedirs(out_dir, exist_ok=True)

sizes = [
    (640, 480),
    (1280, 720),
    (1920, 1080)
]

for w, h in sizes:
    img = Image.new("RGB", (w, h))
    for y in range(h):
        for x in range(w):
            v = int((x + y) * 255 / (w + h))
            img.putpixel((x, y), (v, v, v))
    img.save(f"{out_dir}/grad_{w}_{h}.ppm")

    img = Image.new("RGB", (w, h))
    for y in range(h):
        for x in range(w):
            r = random.randint(0, 255)
            g = random.randint(0, 255)
            b = random.randint(0, 255)
            img.putpixel((x, y), (r, g, b))
    img.save(f"{out_dir}/noise_{w}_{h}.ppm")

    img = Image.new("RGB", (w, h), (128, 128, 128))
    img.save(f"{out_dir}/solid_{w}_{h}.ppm")

print("常规测试图片生成完成")
