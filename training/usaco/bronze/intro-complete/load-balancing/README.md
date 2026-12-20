# Load Balancing

- Silver: [USACO 2016 February Silver](http://www.usaco.org/index.php?page=viewproblem2&cpid=619) (N ≤ 1000)
- Bronze: [USACO 2016 February Bronze](http://www.usaco.org/index.php?page=viewproblem2&cpid=617) (N ≤ 100)
- USACO Guide: [Bronze › Intro to Complete Search](https://usaco.guide/bronze/intro-complete)

## Statement

N cows at points with odd coordinates. Place a vertical fence x = a and a horizontal fence y = b (a, b even), splitting the plane into 4 quadrants. Minimize M, the number of cows in the most crowded quadrant.

## Solution idea

- **Candidates:** moving a fence between two consecutive coordinates changes nothing, so a ∈ {xᵢ + 1}, b ∈ {yⱼ + 1}, **chosen independently**.
- **Sweep:** fix a; let L = #{x < a}, R = n − L. Sort by y and raise b, keeping
  bl = #{x < a, y < b}, br = #{x > a, y < b}.
  The quadrants are bl, br, L − bl, R − br.
- **Answer:** min over (a, b) of max(bl, br, L − bl, R − br).
- **Complexity:** O(n²), n choices of a × O(n) sweep.

## Mistakes

- Took a and b from the **same** cow (a = xᵢ + 1, b = yᵢ + 1), which misses most pairs (a, b).
- Recounting all cows for every (a, b) is O(n³): fine for Bronze, too slow for Silver.
- Cows with the same y must all be passed before evaluating b = y + 1.

## What to clean

- `solution.cpp` keeps two sorted copies and swaps pairs; one array sorted by (y, x) is enough (`clean.cpp`).
