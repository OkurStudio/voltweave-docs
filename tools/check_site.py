#!/usr/bin/env python3
"""Checks the built site (site/): every internal link, anchor and image must resolve.

Usage: python tools/check_site.py [site-directory]     (build first: python -m mkdocs build --strict)
Exit code 1 on any finding. External http(s) links are listed, never fetched.
"""
import os
import re
import sys
from html.parser import HTMLParser
from urllib.parse import unquote, urldefrag, urlparse

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SITE = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(ROOT, "site")


class P(HTMLParser):
    def __init__(self):
        super().__init__()
        self.ids, self.links, self.imgs = set(), [], []

    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if "id" in a:
            self.ids.add(a["id"])
        if tag == "a" and a.get("name"):
            self.ids.add(a["name"])
        if tag == "a" and a.get("href"):
            self.links.append(a["href"])
        if tag == "img" and a.get("src"):
            self.imgs.append(a["src"])
        if tag == "link" and a.get("href") and a.get("rel") in ("stylesheet", "icon", "shortcut icon"):
            self.imgs.append(a["href"])


pages = {}
for dp, _, fs in os.walk(SITE):
    for f in fs:
        if f.endswith(".html"):
            full = os.path.join(dp, f)
            p = P()
            p.feed(open(full, encoding="utf-8").read())
            pages[os.path.normpath(full)] = p

findings, external = [], set()


def resolve(page_path, ref):
    u = urlparse(ref)
    base = os.path.dirname(page_path)
    target = os.path.normpath(os.path.join(base, unquote(u.path))) if u.path else page_path
    if os.path.isdir(target):
        target = os.path.join(target, "index.html")
    return target, u.fragment


for page, p in pages.items():
    rel = os.path.relpath(page, SITE)
    if rel == "404.html":  # uses absolute paths below the site_url; it is only served from there
        continue
    for href in p.links:
        if href.startswith(("http://", "https://")):
            external.add(href)
            continue
        if href.startswith(("mailto:", "javascript:", "data:")):
            continue
        target, frag = resolve(page, href)
        if not os.path.exists(target):
            findings.append(f"{rel}: broken link {href}")
        elif frag and target in pages and frag not in pages[target].ids:
            findings.append(f"{rel}: missing anchor {href}")
    for src in p.imgs:
        if src.startswith(("http://", "https://", "data:")):
            external.add(src)
            continue
        target, _ = resolve(page, src)
        if not os.path.exists(target):
            findings.append(f"{rel}: missing file {src}")

for f in findings:
    print("FINDING:", f)
print(f"{len(pages)} pages checked, {len(findings)} finding(s), {len(external)} distinct external addresses (not fetched)")
if external:
    for e in sorted(external):
        print("  external:", e)
sys.exit(1 if findings else 0)
