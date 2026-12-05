from PIL import Image
import os
import random

out_dir = "./tests/data"
os.makedirs(out_dir, exist_ok=True)

edge_sizes = [
    (1,1),
    (3,5),
    (17,13),
    (999,1),
    (7, 513)
]

for w, h in edge_sizes:
    img = Image.new("RGB", (w, h))
    for y in range(h):
        for x in range(w):
            c = random.randint(0, 255)
            img.putpixel((x,y), (c,c,c))
    img.save(f"{out_dir}/edge_{w}_{h}.ppm")

print("边界图片生成完成")
