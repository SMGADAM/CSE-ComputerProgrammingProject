# Testing

## Automated Test Status

Each operation in `Operations.h` has a dedicated test file that documents its sample inputs and expected results at the top. The operation tests are registered with CTest alongside the existing grouped and integration tests.

| Executable | Category | Verified Coverage |
|---|---|---|
| `test_parser` | Parser | Real, complex, dimensions, malformed syntax, exponent, 100×100, over-limit |
| `test_basic_operations` | Basic operations | Addition, subtraction, multiplication, transpose, identity, zero, rectangular, invalid dimensions |
| `test_advanced_operations` | Advanced operations | 1×1/2×2/3×3 determinants, pivoting, singular, inverse, power, division |
| `test_add_matrices` | Addition | Sample matrices, expected sum, incompatible dimensions |
| `test_subtract_matrices` | Subtraction | Sample matrices, expected difference, incompatible dimensions |
| `test_multiply_matrices` | Multiplication | Rectangular sample matrices, expected product, incompatible dimensions |
| `test_power_matrix` | Power | Sample matrix cubed, invalid exponent, nonsquare matrix |
| `test_transpose_matrix` | Transpose | Rectangular sample matrix and expected transposed result |
| `test_determinant` | Determinant | Sample determinant, singular matrix, nonsquare matrix |
| `test_inverse_matrix` | Inverse | Sample inverse and singular/nonsquare matrices |
| `test_divide_matrices` | Division | Sample matrix division, singular divisor, incompatible dimensions |
| `test_complex` | Complex operations | Every required mathematical operation with complex inputs |
| `test_formatter` | Formatting | Real, imaginary, negative imaginary, negative zero, separators |
| `test_integration` | End-to-end functions | Required exact examples and mathematical properties |

## End-to-end examples to verify with the executable

| Input | Expected |
|---|---|
| `[1 2;3 4]\n+\n[5 6;7 8]` | `[6 8;10 12]` |
| `[5 6;7 8]\n-\n[1 2;3 4]` | `[4 4;4 4]` |
| `[1 2;3 4]\n*\n[5 6;7 8]` | `[19 22;43 50]` |
| `[1 2;3 4]\n^\n2` | `[7 10;15 22]` |
| `[1 2 3;4 5 6]\nT` | `[1 4;2 5;3 6]` |
| `[1 2;3 4]\nD` | `[-2]` |
| `[1 2;3 4]\nI` | `[-2 1;1.5 -0.5]` |
| `[1 2;3 4]\n/\n[1 0;0 1]` | `[1 2;3 4]` |
| `[1 2;3]` or unknown operator | `ERROR` |
