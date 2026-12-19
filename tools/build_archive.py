#!/usr/bin/env python3
"""Builds a frozen, older version of the documentation as a static sub-site.

The old pages are not copied into the working tree. They are exported from a fixed
git commit, a banner template is added, the site address is moved to the archive
folder, and the result is built into OUTDIR.

    python tools/build_archive.py <commit> <outdir> <archive-folder-name>

Example (what the publishing workflow runs):

    python tools/build_archive.py 1548caf site/0.2 0.2
"""
import io
import os
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE_URL = "https://okurstudio.github.io/voltweave-docs/"


def main() -> int:
    if len(sys.argv) != 4:
        print(__doc__)
        return 2
    commit, outdir, folder = sys.argv[1:]
    outdir = os.path.abspath(outdir)

    data = subprocess.run(["git", "archive", commit], cwd=ROOT, check=True, capture_output=True).stdout
    work = tempfile.mkdtemp(prefix="vwv_archive_")
    try:
        with tarfile.open(fileobj=io.BytesIO(data)) as tar:
            tar.extractall(work)

        cfg_path = os.path.join(work, "mkdocs.yml")
        with open(cfg_path, encoding="utf-8") as f:
            cfg = f.read()

        cfg, n = re.subn(r"^site_url:.*$", f"site_url: {BASE_URL}{folder}/", cfg, count=1, flags=re.M)
        if n != 1:
            print("site_url not found in the archived mkdocs.yml")
            return 1
        # custom_dir goes under the existing theme block.
        cfg, n = re.subn(r"^theme:\s*\n", "theme:\n  custom_dir: overrides\n", cfg, count=1, flags=re.M)
        if n != 1:
            print("theme block not found in the archived mkdocs.yml")
            return 1
        with open(cfg_path, "w", encoding="utf-8") as f:
            f.write(cfg)

        shutil.copytree(os.path.join(ROOT, "archive", "overrides"), os.path.join(work, "overrides"))

        if os.path.isdir(outdir):
            shutil.rmtree(outdir)
        subprocess.run([sys.executable, "-m", "mkdocs", "build", "-q", "-d", outdir], cwd=work, check=True)
        print(f"Archive {commit} built into {outdir}")
        return 0
    finally:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
