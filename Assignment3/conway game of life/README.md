# Question 1: Conway's Game of Life

## Overview & Approach
* **Objective:** Simulate cellular automaton evolution across $G$ generations on an $N \times N$ grid loaded via command-line file input.
* **Key Concepts:** Double-buffered 2D dynamic memory (`int **curr_grid`, `int **next_grid`), $O(1)$ pointer swapping per generation, out-of-bounds zero-padding, and reverse-order memory deallocation.
* **Complexity:** $O(G \cdot N^2)$ time, $O(N^2)$ auxiliary space.

## Handwritten Brainstorming & Flowchart
![Conway Flowchart](./flowchar.png)

## Handwritten Pseudocode
![Conway Pseudocode](./pseudocode.png)

## Execution Screenshots
### Test Case 1: Sample 5x5 Grid (10 Generations)
![Run 1](./screenshot1.png)

### Test Case 2: Custom Grid Configuration
![Run 2](./screenshot2.png)