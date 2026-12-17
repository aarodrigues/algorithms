"""Load a study module by its path, relative to the python/ folder.

Loading by path (instead of adding every folder to sys.path) avoids clashes
with the standard library: data_structures/Queue/queue.py would otherwise
shadow Python's own `queue` module.
"""

import importlib.util
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def load(relative_path):
    path = ROOT / relative_path
    name = "study_" + "_".join(path.relative_to(ROOT).with_suffix("").parts)
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module
