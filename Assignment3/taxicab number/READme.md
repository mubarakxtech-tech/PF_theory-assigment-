# Question 6: First N Ramanujan-Hardy Taxicab Numbers

## Overview & Approach
* **Objective:** Generate the first $N$ positive integers expressible as the sum of two positive cubes in at least two distinct ways ($a^3 + b^3 = c^3 + d^3$) in strictly ascending order without a hardcoded upper bound.
* **Key Concepts:** Custom dynamically resizing Min-Heap (`realloc`) seeded with $(1, 1)$ that expands the $(a, b)$ search frontier lazily, `unsigned long long` 64-bit arithmetic to prevent cube overflow, and adjacent duplicate detection (`curr.sum == prev.sum`).
* **Complexity:** $O(K \log K)$ time where $K$ is the number of cube pairs explored up to the $N$-th taxicab number.

## Handwritten Brainstorming & Flowchart
![Taxicab Flowchart](./flow.png)

## Handwritten Pseudocode
![Taxicab Pseudocode](./pseudocode.png)

## Execution Screenshots
### Test Case 1: N = 3
![Run 1](./screensho1.png)

### Test Case 2: N = 6 (Unbounded Expansion Beyond 100,000)
![Run 2](./screensho.png)