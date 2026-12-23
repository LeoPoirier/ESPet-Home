#!/usr/bin/env python3
"""Checks that the names in __init__.py and the packages match the C++ ones.

    python3 tests/test_names.py /tmp/test_pet
"""

import ast
from pathlib import Path
import re
import subprocess
import sys

root = Path(__file__).parent.parent
wanted = {}
for line in subprocess.check_output([sys.argv[1], "names"], text=True).splitlines():
    kind, name = line.split(" ", 1)
    wanted.setdefault(kind, []).append(name)

tree = ast.parse((root / "components/espet/__init__.py").read_text())
found = {
    node.targets[0].id: list(ast.literal_eval(node.value))
    for node in tree.body
    if isinstance(node, ast.Assign) and node.targets[0].id in wanted
}
debug = "".join((root / "packages" / f).read_text() for f in ("debug.yaml", "pet.yaml"))
template = (root / "components/espet/detect.jinja").read_text()
ok = True
for kind, names in wanted.items():
    simple = [n.lower().replace(" ", "_") for n in names]
    if kind == "NOTIFICATIONS":
        for name in names:
            # gas, smoke and carbon_monoxide are Home Assistant's own names
            # and the pet adds these two itself
            if f"'{name}'" not in template and name not in ("rain_soon", "high_power"):
                ok = False
                print(f"'{name}' is missing in detect.jinja")
    elif found[kind] != simple:
        ok = False
        print(f"{kind} differ in __init__.py:", set(found[kind]) ^ set(simple))
    for name in names:
        if not re.search(rf'^ +- "?{re.escape(name)}"?$', debug, re.M):
            ok = False
            print(f"{kind}: '{name}' is missing in the packages")
print("Names match" if ok else "Names do not match")
sys.exit(not ok)
