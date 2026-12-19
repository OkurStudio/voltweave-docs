#!/usr/bin/env python3
"""Checks an offline export (tools/export_plugin_docs.py): every relative link and image must point to an existing file,
and no website-only syntax may be left over. Usage: python tools/check_export.py <Docs folder>"""
import os
import re
import sys

root = os.path.abspath(sys.argv[1])
findings = []
leftovers = [r"^\s*!!!\s", r"^\s*\?\?\?", r'^\s*===\s+"', r"--8<--", r"<div", r"<figure", r"\.md-button", r":material-"]
for dirpath, _, files in os.walk(root):
    for fn in files:
        if not fn.endswith(".md"):
            continue
        path = os.path.join(dirpath, fn)
        rel = os.path.relpath(path, root)
        text = open(path, encoding="utf-8").read()
        in_code = False
        for n, line in enumerate(text.split("\n"), 1):
            if line.strip().startswith("```"):
                in_code = not in_code
            if in_code:
                continue
            for pat in leftovers:
                if re.search(pat, line):
                    findings.append(f"{rel}:{n}: leftover site syntax {pat}")
            for target in re.findall(r"\]\(([^)\s]+)\)", line):
                if re.match(r"^(https?:|mailto:|#)", target):
                    continue
                t = target.split("#")[0]
                if t and not os.path.exists(os.path.normpath(os.path.join(dirpath, t))):
                    findings.append(f"{rel}:{n}: broken link {target}")
for f in findings:
    print(f)
print(f"{len(findings)} finding(s)")
sys.exit(1 if findings else 0)
