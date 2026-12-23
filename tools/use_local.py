#!/usr/bin/env python3
"""Turns an install file into one that uses the code in this folder instead of GitHub, to test it.

    python3 tools/use_local.py examples/install.yaml > examples/local.yaml
    esphome run examples/local.yaml
"""

import re
import sys

text = open(sys.argv[1], encoding="utf-8").read()
text, packages = re.subn(
    r"packages:\n  espet:\n.*?(?=\n\n)",
    "packages:\n  pet: !include ../packages/pet.yaml\n  web: !include ../packages/web.yaml",
    text,
    flags=re.S,
)
text, components = re.subn(
    r"external_components:\n.*?(?=\n\n)",
    "external_components:\n  - source: {type: local, path: ../components}",
    text,
    flags=re.S,
)
if packages != 1 or components != 1:
    sys.exit("This is not an install file")
print(text, end="")
