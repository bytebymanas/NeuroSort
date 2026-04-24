# NeuroSort

NeuroSort is a compact SFML visualizer for sorting algorithms. It blends clean motion, live metrics, and a heads-up HUD into a crisp, fast demo that feels like a mini lab for algorithms.

## Why it hits

- Quick Sort, Merge Sort, Heap Sort with animated bars
- Live metrics (time, comparisons, swaps, stability)
- One-key benchmark mode for side-by-side results
- CSV data input for easy dataset swaps

## Build and Run (macOS)

```bash
cmake -S . -B build
cmake --build build --config Release
./build/NeuroSort
```

Custom dataset:

```bash
./build/NeuroSort path/to/data.csv
```

## Controls

- `1`, `2`, `3` select algorithm
- `Enter` start sort
- `C` compare all
- `R` reset data
- `+` / `-` speed up or slow down

## Project Layout

- `main.cpp` and the `*.cpp` / `*.h` files are the core source
- `data.csv` is the default dataset
- `sansation.ttf` is the UI font
- `SFML-2.5.1/` is the bundled dependency (kept for reference)

## Notes

- No external APIs or network calls.
- Runtime dependency is SFML.