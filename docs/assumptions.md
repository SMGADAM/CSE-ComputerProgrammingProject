# Implementation Assumptions

These choices are genuine implementation assumptions, not additional project restrictions.

- Complex numbers are written in Cartesian form with `i` or `I`, for example `3+4i`, `3-4i`, `5i`, `i`, `-i`, and real numbers such as `2.5`.
- Optional spaces inside a complex token are not accepted. Spaces separate matrix elements.
- Scientific real notation such as `1e2` is accepted for a real value.
- Rows and columns are limited to 100 by 100.
- Matrix division means `A * inverse(B)`.
- Gaussian elimination with partial pivoting is used for determinant, inverse, and singular detection.
- Singular matrices are rejected using a numerical tolerance of `1e-10 * max(1, largest matrix element magnitude)`.
- Output precision uses 10 significant digits.
- Values with magnitude below `1e-12` are formatted as zero.
- Pure imaginary values print as `i`, `-i`, or `<number>i`.
- Complex values print with `+` or `-` between real and imaginary parts, never `+-`.
- A square matrix containing a pivot with magnitude below the tolerance is considered singular.
