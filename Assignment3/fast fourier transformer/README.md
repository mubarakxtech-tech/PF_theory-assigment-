# Question 2: 3D Fast Fourier Transform (3D-FFT)

## Overview & Approach
* **Objective:** Compute the 3D discrete Fourier spectrum of an $N \times N \times N$ spatial grid in $O(N^3 \log N)$ time.
* **Key Concepts:** In-place iterative Cooley-Tukey 1D-FFT with bit-reversal permutation, temporary 1D column buffers in `fft2D`, contiguous $N^3$ flat memory mapped to `float ***` Iliffe vectors, and a Stage 2 3D volume transpose (`Trans[z][y][x] = Orig[x][y][z]`) to preserve CPU cache locality along the $Z$-axis.
* **Complexity:** $O(N^3 \log N)$ time, $O(N^3)$ contiguous heap space.

## Handwritten Brainstorming & Flowchart
![3D-FFT Flowchart](./flowchart.png)

## Handwritten Pseudocode
![3D-FFT Pseudocode](./pseudo1.png)
## Handwritten Pseudocode
![3D-FFT Pseudocode](./pseudo2.png)

## Execution Screenshots
### Test Case 1: N = 4 Sample Input (`grid3d.txt`)
![Run 1](./screenshot1.png)

### Test Case 2: Custom Power-of-2 Volume
![Run 2](./screenshot2.png)