# 🌀 Mandelbrot Fractal Generator

This project visualizes the **Mandelbrot set** — a famous mathematical fractal — by mapping points from the complex plane to pixel coordinates on an image.

The program defines the iterative equation:

`zₙ₊₁ = zₙ² + c`

where:
- `z` starts at `0 + 0i`
- `c` represents a point on the complex plane (corresponding to each pixel)

---

### 🎨 How It Works

For each pixel:
1. We map its screen coordinates `(x, y)` to a corresponding complex number `c = real + imag·i`.
2. We iteratively apply the Mandelbrot equation until `|z| > 2` or a maximum number of iterations is reached.
3. The number of iterations before divergence determines the pixel’s color:
   - Points that **never diverge** (belonging to the Mandelbrot set) are colored **black**.
   - Points that **escape earlier** are assigned colors based on their “escape speed,” creating the characteristic fractal gradients.

Finally, the computed pixel data is written to a **PNG image**, producing the intricate, self-similar patterns of the Mandelbrot set.

---

### 🧠 Summary

| Concept | Meaning |
|----------|----------|
| Each pixel | A complex number on the plane |
| Equation | `z = z² + c` |
| Escape condition | `|z| > 2` |
| Color | Based on iteration count |
| Output | PNG image of the fractal |

---

### ⚙️ Build & Run

Compile and run using:

```bash
g++ mandelbrot.cpp -o mandelbrot
./mandelbrot
