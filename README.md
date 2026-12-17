# algorithms
Main algorithms implementations 

## Running the tests

Python (needs `pytest`, see `python/requirements-dev.txt`):

```sh
cd python
pytest
```

C++ (needs CMake 3.25+, Ninja and a C++20 compiler; GoogleTest is downloaded if it isn't installed):

```sh
cd c++
cmake --preset dev          # configure into c++/build/dev
cmake --build --preset dev  # keeps going if one target fails to compile
ctest --preset dev
```

Presets (see `c++/CMakePresets.json`):

| Preset    | What it does                                             |
|-----------|----------------------------------------------------------|
| `dev`     | Debug build with AddressSanitizer and UBSan              |
| `leaks`   | Same as `dev`, and tests also fail on memory leaks       |
| `release` | Optimized build without sanitizers                       |
| `ci`      | What GitHub Actions runs                                 |

Leak checking is off in `dev` until the data structures free their memory.
Each preset also writes `compile_commands.json` for clangd/VS Code.
