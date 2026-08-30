# Sorting & Searching Algorithm Comparator

A C++ console tool that runs multiple sorting and searching algorithms on the same input and reports comparison/swap counts, so the efficiency difference between algorithms is visible rather than just theoretical.

## Features

- **Sorting:** Bubble Sort, Insertion Sort, Merge Sort — each tracked for comparisons and swaps
- **Searching:** Linear Search, Binary Search — each tracked for comparisons
- Runs all algorithms on the *same* input array for a fair, side-by-side comparison

## Tech Stack

- C++17, STL (`<vector>`, `<algorithm>`)

## What This Project Demonstrates

- Understanding of algorithmic complexity (O(n²) vs O(n log n)) shown empirically, not just cited
- Recursive divide-and-conquer implementation (Merge Sort)
- Pass-by-value vs pass-by-reference used deliberately (each sort gets a fresh copy of the array so results are comparable)

## How to Build & Run

```bash
g++ -std=c++17 -Wall main.cpp -o comparator
./comparator
```

## Sample Output

```
Original array: [ 5 3 8 1 9 2 ]

Bubble Sort    -> Comparisons: 15, Swaps: 8
Insertion Sort -> Comparisons: 11, Swaps: 8
Merge Sort     -> Comparisons: 11, Swaps: 16
```

## Possible Future Improvements

- Add Quick Sort and Heap Sort for comparison
- Add execution-time benchmarking (`<chrono>`) alongside comparison/swap counts
- Visualize the sorting process step-by-step in the console

## Author

Atiqa Maryam — Final-year Computer Science student
