#!/usr/bin/env python3
"""Exports the documentation pages as plain, GitHub-style Markdown for the plugin package (offline copy).

The website is the single source of truth. The plugin ships this export in its Docs folder so that the two can
never disagree. What the export does with the MkDocs-only syntax:

  * snippet includes (--8<-- "File") are replaced by the file content,
  * admonitions (!!! note) become block quotes, content tabs (=== "Title") become bold titles,
  * HTML wrappers (div, figure, span) and the theme's button/emoji markers are removed,
  * images under assets/img/blueprints and assets/img/editor are copied to Docs/images and linked relatively;
    the large brand and demo pictures are not shipped and are replaced by a short text pointing to the website,
  * relative links between pages stay valid because the folder structure is the same as the site's.

Usage:  python tools/export_plugin_docs.py <output Docs folder> [--version 2.0.0]
The output folder is emptied first (only *.md files and the images folder are removed).
"""
import os
import re
import shutil
import sys

import yaml

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DOCS = os.path.join(ROOT, "docs")
SNIPPETS = os.path.join(ROOT, "snippets")
SHIPPED_IMAGE_DIRS = ("blueprints", "editor")
ONLINE = "https://okurstudio.github.io/voltweave-docs/"


def load_nav():
    class L(yaml.SafeLoader):
        pass

    L.add_multi_constructor("tag:yaml.org,2002:python/", lambda loader, suffix, node: None)
    L.add_multi_constructor("!", lambda loader, suffix, node: None)
    with open(os.path.join(ROOT, "mkdocs.yml"), encoding="utf-8") as f:
        return yaml.load(f, Loader=L)["nav"]


def flatten(nav, trail=()):
    for item in nav:
        for title, value in item.items():
            if isinstance(value, list):
                yield from flatten(value, trail + (title,))
            elif not str(value).startswith("http"):
                yield trail, title, value


def image_ref(src, page_rel, alt):
    """Returns the Markdown for an image, or a text note for pictures that are not shipped."""
    m = re.search(r"assets/img/([a-z]+)/([^/\s)]+)$", src)
    if m and m.group(1) in SHIPPED_IMAGE_DIRS:
        depth = page_rel.count("/")
        prefix = "../" * depth
        return f"![{alt}]({prefix}images/{m.group(1)}/{m.group(2)})"
    return f"*[Picture: {alt} - shown in the online documentation]*" if alt else ""


def convert(text, page_rel):
    lines = text.replace("\r\n", "\n").split("\n")
    out = []
    i = 0
    in_fence = False
    in_figure = False
    while i < len(lines):
        line = lines[i]

        # snippet include inside or outside a fence
        m = re.match(r"^(\s*)--8<--\s+\"([^\"]+)\"\s*$", line)
        if m:
            path = os.path.join(SNIPPETS, m.group(2))
            with open(path, encoding="utf-8") as f:
                body = f.read().replace("\r\n", "\n").rstrip("\n")
            ind = m.group(1)
            out.extend((ind + b if b else b) for b in body.split("\n"))
            i += 1
            continue

        # admonition or collapsible block
        m = re.match(r"^(\s*)(!!!|\?\?\?\+?)\s+(\w+)(?:\s+\"(.*)\")?\s*$", line)
        if m and not in_fence:
            base = m.group(1)
            kind = m.group(3).capitalize()
            title = m.group(4)
            block = []
            i += 1
            while i < len(lines) and (lines[i].strip() == "" or lines[i].startswith(base + "    ")):
                block.append(lines[i][len(base) + 4:] if lines[i].strip() else "")
                i += 1
            while block and block[-1] == "":
                block.pop()
            inner = convert("\n".join(block), page_rel).split("\n")
            head = f"**{kind}" + (f": {title}" if title else "") + "**"
            out.append(f"{base}> {head}")
            out.append(f"{base}>")
            out.extend(f"{base}> {b}".rstrip() for b in inner)
            out.append("")
            continue

        # content tab
        m = re.match(r"^(\s*)===\s+\"(.*)\"\s*$", line)
        if m and not in_fence:
            base = m.group(1)
            block = []
            i += 1
            while i < len(lines) and (lines[i].strip() == "" or lines[i].startswith(base + "    ")):
                block.append(lines[i][len(base) + 4:] if lines[i].strip() else "")
                i += 1
            while block and block[-1] == "":
                block.pop()
            out.append(f"{base}**{m.group(2)}**")
            out.append("")
            out.extend(convert("\n".join(block), page_rel).split("\n"))
            out.append("")
            continue

        if line.strip().startswith("```"):
            in_fence = not in_fence

        if not in_fence:
            # html wrappers
            if re.match(r"^\s*<figure\b[^>]*>\s*$", line):
                in_figure = True
                i += 1
                continue
            if re.match(r"^\s*</figure>\s*$", line):
                in_figure = False
                out.append("")
                i += 1
                continue
            if re.match(r"^\s*</?div\b[^>]*>\s*$", line):
                i += 1
                continue
            if in_figure:
                line = line.strip()
                if line.startswith("<figcaption>"):
                    out.append("")
            line = re.sub(r"</?figcaption>", "", line)
            line = re.sub(r"<br\s*/?>", "  ", line)
            line = re.sub(r"</?span>", " ", line)
            line = re.sub(r"\{\s*\.md-button[^}]*\}", "", line)
            line = re.sub(r":(material|octicons|fontawesome)-[a-z0-9-]+:\s*", "", line)

            def sub_img(mm):
                return image_ref(mm.group(2), page_rel, mm.group(1))

            line = re.sub(r"!\[([^\]]*)\]\(([^)\s]+)\)", sub_img, line)
        out.append(line)
        i += 1
    return "\n".join(out)


def tidy(text):
    text = re.sub(r"\n{3,}", "\n\n", text)
    return text.strip() + "\n"


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    outdir = os.path.abspath(sys.argv[1])
    version = "2.0.0"
    if "--version" in sys.argv:
        version = sys.argv[sys.argv.index("--version") + 1]

    os.makedirs(outdir, exist_ok=True)
    for root, dirs, files in os.walk(outdir, topdown=False):
        for fn in files:
            if fn.endswith(".md"):
                os.remove(os.path.join(root, fn))
        if root != outdir and not os.listdir(root):
            os.rmdir(root)
    shutil.rmtree(os.path.join(outdir, "images"), ignore_errors=True)

    for d in SHIPPED_IMAGE_DIRS:
        shutil.copytree(os.path.join(DOCS, "assets", "img", d), os.path.join(outdir, "images", d))

    pages = list(flatten(load_nav()))
    count = 0
    for trail, title, rel in pages:
        src = os.path.join(DOCS, rel)
        with open(src, encoding="utf-8") as f:
            text = f.read()
        text = re.sub(r"\A---\n.*?\n---\n", "", text.replace("\r\n", "\n"), count=1, flags=re.S)
        text = convert(text, rel)
        note = (f"> Offline copy of the Voltweave {version} documentation, exported from the website. "
                f"The online version is always the latest: {ONLINE}\n\n")
        dest = os.path.join(outdir, rel)
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        with open(dest, "w", encoding="utf-8", newline="\n") as f:
            f.write(note + tidy(text))
        count += 1

    # table of contents
    toc = [f"# Voltweave {version} documentation (offline copy)", "",
           f"These pages are exported from the website, which is always the latest version: {ONLINE}", "",
           "Start with [Quick start](getting-started/quick-start.md), then [Core concepts](concepts/core-concepts.md).", ""]
    last = None
    for trail, title, rel in pages:
        section = " / ".join(trail)
        if section != last:
            toc += ["", f"## {section}" if section else "## Home", ""]
            last = section
        toc.append(f"* [{title}]({rel})")
    with open(os.path.join(outdir, "README.md"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(toc) + "\n")
    print(f"Exported {count} pages and an index to {outdir}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
