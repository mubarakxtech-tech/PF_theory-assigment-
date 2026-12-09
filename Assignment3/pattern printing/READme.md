# Questions 4 & 5: Geometric Star Patterns (Hollow Pentagon & 5-Pointed Star)

## Overview & Approach
* **Objective:** Render scalable hollow ASCII geometric shapes—a 5-sided hollow pentagon (`polgon.c`) and a hollow 5-pointed star (`star.c`)—for any odd integer $N \ge 3$.
* **Key Concepts:** Odd-$N$ center-column alignment, piecewise row-zone decomposition, and linear boundary equations for outer diagonals and inner V-notches.
* **Complexity:** $O(N^2)$ time, $O(1)$ space.

---

## Question 4: Hollow Pentagon (`polgon.c`)

### Handwritten Brainstorming & Flowchart
![Pentagon Flowchart Part 1](./flowq4.png)
![Pentagon Flowchart Part 2](./flowq4(2).png)

### Handwritten Pseudocode
![Pentagon Pseudocode](./pseudoq4.png)

### Execution Screenshots
#### Test Case 1: N = 7
![Pentagon Run N = 7](./7.png)

#### Test Case 2: N = 21
![Pentagon Run N = 21](./21.png)

---

## Question 5: Hollow 5-Pointed Star (`star.c`)

### Handwritten Brainstorming & Flowchart
![Star Flowchart](./flowq5.png)

### Handwritten Pseudocode
![Star Pseudocode](./pseudoq5.png)

### Execution Screenshots
#### Test Case 1: N = 7
![Star Run N = 7](./7q5.png)

#### Test Case 2: N = 21
![Star Run N = 21](./21q(5).png)