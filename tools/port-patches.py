#!/usr/bin/env python3
"""Write the commits on top of upstream as the patches of a port.

usage: port-patches.py tree bases patchdir

  tree      checkout whose repositories hold the commits
  bases     file with a "path revision" line for each repository, relative to
            the tree, where revision is the one of upstream
  patchdir  directory of the port; its patch-* files are replaced

There is one patch for each changed file, named as make makepatch does.  The
subjects of the commits that made the change come before it.
"""

import os
import pathlib
import subprocess
import sys


LONGEST_NAME = 80


def git(repository, *arguments):
    return subprocess.run(["git", "-C", repository, *arguments], check=True,
                          capture_output=True, text=True,
                          env={**os.environ, "TZ": "UTC"}).stdout


def patch_name(path):
    """Name a patch after its file, less directories if it is too long."""
    parts = path.replace("_", "__").split("/")
    while len(name := "patch-" + "_".join(parts)) >= LONGEST_NAME:
        del parts[0]
    return name


def port_header(diff, path, date):
    """Replace the header of git with the one that make makepatch writes."""
    lines = diff.splitlines(keepends=True)
    start = next(i for i, line in enumerate(lines) if line.startswith("--- "))
    return "".join([f"--- {path}.orig\t{date} UTC\n", f"+++ {path}\n",
                    *lines[start + 2:]])


def patches(tree, directory, base):
    repository = tree / directory
    if git(repository, "status", "--porcelain", "--untracked-files=no"):
        sys.exit(f"{repository}: has changes that are not committed")
    date = git(repository, "log", "--max-count=1", "--format=%cd",
               "--date=format-local:%Y-%m-%d %H:%M:%S", base).strip()
    names = git(repository, "diff", "--name-only", "--no-renames", base,
                "HEAD").splitlines()
    for name in names:
        if is_test(name):
            continue
        path = (pathlib.PurePath(directory) / name).as_posix()
        diff = git(repository, "diff", "--no-renames", "--no-color", base,
                   "HEAD", "--", name)
        subjects = git(repository, "log", "--reverse", "--format=%s",
                       f"{base}..HEAD", "--", name)
        yield path, subjects + "\n" + port_header(diff, path, date)


def is_test(name):
    """The port does not build the tests, and leaves some of them out."""
    path = pathlib.PurePath(name)
    return ("test" in path.parts[:-1]
            or "testing" in path.parts[:-1] and path.suffix in (".cc", ".h")
            or path.stem.endswith(("_test", "_unittests")))


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__.split("\n\n")[1])
    tree, bases, target = map(pathlib.Path, sys.argv[1:])
    entries = [line.split() for line in bases.read_text().splitlines()
               if line and not line.startswith("#")]
    result = {}
    for directory, base in entries:
        for path, text in patches(tree, directory, base):
            if patch_name(path) in result:
                sys.exit(f"{path}: another file has the same patch name")
            result[patch_name(path)] = text
    for old in target.glob("patch-*"):
        old.unlink()
    for name, text in result.items():
        (target / name).write_text(text)
    print(f"{len(result)} patches")


if __name__ == "__main__":
    main()
