# Reproduce the documentation visual

The native executable uses the real library with a deterministic noisy step input. No board, Python packages, or graphics libraries are required.

```sh
cmake -S extras/test -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/filter_visual docs/images/response.svg
```

With Visual Studio, run `build/Release/filter_visual.exe` instead. SVG text and paths are generated locally; the files work in light and dark GitHub themes.
