# Question 3: Polymorphic Geometry Engine

## Overview & Approach
* **Objective:** Simulate object-oriented runtime polymorphism in pure C to compute Area, Perimeter/Length, and Distance from Origin across heterogeneous shapes (`Dot`, `Line`, `Triangle`, `Square`, `Rectangle`).
* **Key Concepts:** Zero-offset struct layout guarantee (`int type` as the first member of every struct), generic `void *shapes[]` storage, and type-safe pointer casting inside `calculateProperty()`.
* **Complexity:** $O(1)$ time and space per shape query.

## Handwritten Brainstorming & Flowchart
![Polymorphic Engine Flowchart](./flowchart.png)

## Handwritten Pseudocode
![Polymorphic Engine Pseudocode](./pseudocode1.png)
## Handwritten Pseudocode
![Polymorphic Engine Pseudocode](./pseudocode2.png)

## Execution Screenshots
### Test Case 1: Standard 5-Shape Suite
![Run 1](./screenshot1.png)

### Test Case 2: Custom Coordinates & Dimensions
![Run 2](./screenshot2.png)