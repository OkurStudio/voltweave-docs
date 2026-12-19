#!/usr/bin/env python3
"""Decodes an editor capture (base64 PNG inside a saved MCP tool result) into an image file.
Usage: python tools/save_capture.py <saved result .txt> <out.png> [crop x0 y0 x1 y1]
Used to produce the editor screenshots of the documentation; needs Pillow for cropping."""
import base64, json, re, sys
raw = open(sys.argv[1], encoding="utf-8").read()
try:
    obj = json.loads(raw)
except ValueError:
    obj = None
data = None
def find(o):
    if isinstance(o, dict):
        if "data" in o and "mimeType" in o:
            return o["data"]
        for v in o.values():
            r = find(v)
            if r: return r
    elif isinstance(o, list):
        for v in o:
            r = find(v)
            if r: return r
if obj is not None:
    data = find(obj)
if data is None:
    m = re.search(r'"data"\s*:\s*"([A-Za-z0-9+/=]+)"', raw)
    data = m.group(1)
png = base64.b64decode(data)
open(sys.argv[2], "wb").write(png)
if len(sys.argv) >= 7:
    from PIL import Image
    im = Image.open(sys.argv[2]); box = tuple(int(v) for v in sys.argv[3:7]); im.crop(box).save(sys.argv[2])
from PIL import Image
print(sys.argv[2], Image.open(sys.argv[2]).size)
