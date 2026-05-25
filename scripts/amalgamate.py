#!/usr/bin/env python3

"""Generate a single-header distribution for coramux.

The script combines the public headers and the implementation sources that are
part of the library build into single_include/coramux.hpp.
"""

from __future__ import annotations

import re
import argparse
import datetime
import subprocess
from pathlib import Path

# Configuration

ROOT = Path(__file__).resolve().parents[1]
SEARCH_PATHS = [ROOT / "include", ROOT / "src"]
INCLUDE_DIR = ROOT / "include" / "coramux"
SRC_DIR = ROOT / "src" / "coramux"
OUTPUT = ROOT / "single_include" / "coramux.hpp"


HEADER_ORDER = [
    INCLUDE_DIR / "details" / "compiler.hpp",
    INCLUDE_DIR / "details" / "platform.hpp",
    INCLUDE_DIR / "details" / "version.hpp",
    INCLUDE_DIR / "details" / "warnings.hpp",
    INCLUDE_DIR / "macros.hpp",
    INCLUDE_DIR / "config.hpp",
    INCLUDE_DIR / "color.hpp",
    INCLUDE_DIR / "exceptions.hpp",
    INCLUDE_DIR / "renderer.hpp",
    INCLUDE_DIR / "terminal.hpp",
    INCLUDE_DIR / "component.hpp",
    INCLUDE_DIR / "app.hpp",
    INCLUDE_DIR / "widget" / "progress.hpp",
]

SOURCE_FILES = [
    SRC_DIR / "app.cpp",
    SRC_DIR / "color.cpp",
    SRC_DIR / "terminal.cpp",
    SRC_DIR / "renderer.cpp",
    SRC_DIR / "component.cpp",
    SRC_DIR / "platform" / "posix.cpp",
    SRC_DIR / "platform" / "windows.cpp",
]


# Helper names that would otherwise collide when the implementation sources are
# concatenated into a single translation unit.
SOURCE_RENAMES = {
    SRC_DIR / "coramux" / "renderer.cpp": {
        "decode_utf8": "renderer_decode_utf8",
    },
    SRC_DIR / "coramux" / "component.cpp": {
        "decode_utf8": "component_decode_utf8",
    },
}


# Regex (Stricter: Must be at start of line)
LIBRARY_INCLUDE_RE = re.compile(r"^\s*#include\s+<coramux/[^>]+>\s*$", re.MULTILINE)
SYSTEM_INCLUDE_RE = re.compile(r"^\s*#include\s+<([^>]+)>", re.MULTILINE)

GUARD_IFNDEF_RE = re.compile(r"^\s*#\s*ifndef\s+(coramux_\w+)\s*$", re.MULTILINE)
GUARD_DEFINE_RE = re.compile(r"^\s*#\s*define\s+(coramux_\w+)\s*$", re.MULTILINE)
GUARD_ENDIF_RE = re.compile(r"^\s*#\s*endif\s+(\w+)\s*$", re.MULTILINE)


def get_version():
    """Extract version from CMakeLists.txt."""
    try:
        content = (ROOT / "CMakeLists.txt").read_text()
        m = re.search(r"project\(coramux.*?VERSION\s+([\d\.]+)", content, re.DOTALL)
        return m.group(1) if m else "unknown"
    except Exception:
        return "unknown"


def get_git_hash():
    """Get the current git hash."""
    try:
        return (
            subprocess.check_output(["git", "rev-parse", "--short", "HEAD"], cwd=ROOT)
            .decode()
            .strip()
        )
    except Exception:
        return "unknown"


# Info

AUTHOR = "Sackey Ezekiel Etrue"
VERSION = get_version()
GIT_HASH = get_git_hash()
DATETIME = datetime.datetime.now()
LICENSE = ""

COPYRIGHT = """\

"//              Copyright (c) 2025 {author}\n",
"""

TITLE = """\

//              Copyright (c) 2025 {author}


//  Coramux {version_string} ({hash_string})
//  Generated: {generation_time}
//  ----------------------------------------------------------
//  This file is an amalgamation of multiple different files.
//  You probably shouldn't edit it directly.
//  ----------------------------------------------------------


"""


class Amalgamator:
    def __init__(self, args):
        self.output: Path = args.output

    def read_text(self, path: Path) -> str:
        return path.read_text(encoding="utf-8")

    def strip_internal_includes(self, text: str) -> str:
        return LIBRARY_INCLUDE_RE.sub("", text)

    def strip_license(self, lines):
        """Removes coramux license block if found in the first 20 lines."""
        copyright_idx = -1
        for i in range(min(len(lines), 20)):
            line = lines[i].strip()
            if (
                line.startswith("//")
                and "Copyright" in line
                and "Sackey Ezekiel Etrue" in line
            ):
                copyright_idx = i
                break

        if copyright_idx == -1:
            return lines

        start_idx = copyright_idx
        while start_idx > 0 and lines[start_idx - 1].strip().startswith("//"):
            start_idx -= 1

        end_idx = copyright_idx
        while end_idx < len(lines) - 1 and lines[end_idx + 1].strip().startswith("//"):
            end_idx += 1

        return lines[:start_idx] + lines[end_idx + 1 :]

    def apply_renames(self, text: str, renames: dict[str, str]) -> str:
        for old, new in renames.items():
            text = re.sub(rf"\b{re.escape(old)}\b", new, text)
        return text

    def normalize_block(self, text: str) -> str:
        text = text.replace("\r\n", "\n")
        text = self.strip_internal_includes(text)
        return text.rstrip() + "\n"

    def generate_cpp(self) -> str:
        # source contents
        parts: list[str] = []
        for source in SOURCE_FILES:
            if not source.exists():
                continue
            text = self.normalize_block(self.read_text(source))
            text = self.apply_renames(text, SOURCE_RENAMES.get(source, {}))
            parts.append(f"// --- {source.relative_to(ROOT).as_posix()} ---\n")
            parts.append(text)
            parts.append("\n")
        return "".join(parts)

    def generate_hpp(self) -> str:
        # header contents
        parts: list[str] = []

        parts.append("#ifndef CORAMUX_SINGLE_INCLUDE_HPP\n")
        parts.append("#define CORAMUX_SINGLE_INCLUDE_HPP\n\n")
        for header in HEADER_ORDER:
            if not header.exists():
                raise FileNotFoundError(f"Missing header: {header}")
            parts.append(f"// --- {header.relative_to(ROOT).as_posix()} ---\n")
            parts.append(self.normalize_block(self.read_text(header)))
            parts.append("\n")
        parts.append("#endif // CORAMUX_SINGLE_INCLUDE_HPP\n")
        return "".join(parts)

    def generate(self) -> list[str]:

        # header contents
        h_parts: list[str] = []

        h_parts.append("#ifndef CORAMUX_SINGLE_INCLUDE_HPP\n")
        h_parts.append("#define CORAMUX_SINGLE_INCLUDE_HPP\n\n")
        for header in HEADER_ORDER:
            if not header.exists():
                raise FileNotFoundError(f"Missing header: {header}")
            h_parts.append(f"// --- {header.relative_to(ROOT).as_posix()} ---\n")
            h_parts.append(self.normalize_block(self.read_text(header)))
            h_parts.append("\n")
        h_parts.append("#endif // CORAMUX_SINGLE_INCLUDE_HPP\n")
        header_content = "".join(h_parts)

        # source contents
        s_parts: list[str] = []
        for source in SOURCE_FILES:
            if not source.exists():
                continue
            text = self.normalize_block(self.read_text(source))
            text = self.apply_renames(text, SOURCE_RENAMES.get(source, {}))
            s_parts.append(f"// --- {source.relative_to(ROOT).as_posix()} ---\n")
            s_parts.append(text)
            s_parts.append("\n")
        source_content = "".join(s_parts)

        return [header_content, source_content]

    def run(self):
        title = TITLE.format(
            author=AUTHOR,
            hash_string=GIT_HASH,
            version_string=VERSION,
            generation_time=DATETIME,
        )

        header_content, source_content = self.generate()

        parts: list[str] = []
        parts.append("// This file is generated by scripts/amalgamate.py.\n")
        parts.append(title)
        parts.append(header_content)
        parts.append("// --- implementation sources ---\n")
        parts.append(source_content)

        content = "".join(parts)

        self.output.parent.mkdir(parents=True, exist_ok=True)
        self.output.write_text(content, encoding="utf-8")
        print(f"Wrote {self.output.relative_to(ROOT).as_posix()}")


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Generate the coramux single-header amalgamation."
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=OUTPUT,
        help="Path to write the generated header (default: single_include/coramux.hpp)",
    )
    args = parser.parse_args()

    try:
        Amalgamator(args).run()
        print(f"Success! Generated version {VERSION} ({GIT_HASH})")
    except Exception as e:
        print(f"Error: {e}")
        import traceback

        traceback.print_exc()
        return 1

    return 0


if __name__ == "__main__":
    raise SystemExit(main())

# reimplement library use cpp20 features and should be cross platform and should be easy to use
# library features should include:
# - color support (rgb, 256-color, true color)
# - cursor control (moving, hiding, showing, etc.)
# - input handling (keyboard, mouse, etc.)
# - window resizing and layout management
# - text rendering and formatting (including support for unicode and wide characters)
# - progress bars a
# - widgets like text inputs, select boxes, buttons, etc.
# reference:
# - python textual framework
# - python rich library
# - c++ fmt library
# - ink library
# - c++ ncurses library
# the library should be designed to be modular and extensible, allowing users to easily add new features and widgets as needed. It should also provide a simple and intuitive API for developers to work with, making it easy to create complex terminal applications with minimal boilerplate code.
