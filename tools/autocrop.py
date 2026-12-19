#!/usr/bin/env python3
"""Crops a Blueprint graph capture to its nodes (the graph grid is a flat dark background).
Usage: python tools/autocrop.py in.png out.png [margin]"""
import sys
from PIL import Image, ImageChops
src, dst = sys.argv[1], sys.argv[2]
margin = int(sys.argv[3]) if len(sys.argv) > 3 else 28
im = Image.open(src).convert("RGB")
w, h = im.size
g = im.convert("L")
# mask the BLUEPRINT watermark in the lower right corner and the top and bottom edges
px = g.load()
mask = Image.new("L", (w, h), 0)
mp = mask.load()
for y in range(8, h - 8):
    for x in range(0, w):
        if x > w - 360 and y > h - 130:
            continue
        v = px[x, y]
        if v > 62:        # node bodies, wires and text are brighter than the grid (about 30..45)
            mp[x, y] = 255
bbox = mask.getbbox()
if bbox is None:
    raise SystemExit("no content")
l, t, r, b = bbox
l = max(0, l - margin); t = max(0, t - margin); r = min(w, r + margin); b = min(h, b + margin)
im.crop((l, t, r, b)).save(dst)
print(dst, (r - l, b - t))
