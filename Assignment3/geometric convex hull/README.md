# Question 7: Geometric Convex Hull Engine

## Overview & Approach
* **Objective:** Parse 2D points from `points.txt`, compute their minimal enclosing convex polygon, and calculate edge lengths and total perimeter by reusing Question 3's polymorphic `Dot` (`type = 0`), `Line` (`type = 1`), and `calculateProperty()` architecture.
* **Key Concepts:** Andrew's Monotone Chain algorithm, lexicographical sorting via `qsort`, 2D vector cross-product orientation tests ($\le 0$ pops clockwise/collinear interior points), and dynamic `Line` array construction.
* **Complexity:** $O(N \log N)$ time, $O(N)$ space.

## Handwritten Brainstorming & Flowchart
![Convex Hull Flowchart](./flow.png)

## Handwritten Pseudocode
![Convex Hull Pseudocode](./pseudo1.png)
## Handwritten Pseudocode
![Convex Hull Pseudocode](./pseudo2.png)
## Handwritten Pseudocode
![Convex Hull Pseudocode](./pseudo3.png)

## Execution Screenshots
### Test Case 1: Sample 6-Point Dataset (`points.txt`)
![Run 1](./screensho1.png)

### Test Case 2: Custom Multi-Point Dataset
![Run 2](./6screensho.png)