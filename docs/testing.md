# Testing

## Automated Test Status

Six test executables were built and run through CTest. Verified result: 6/6 passed on 2026-12-27.

| Executable | Category | Verified Coverage |
|---|---|---|
| `test_parser` | Parser | Real, complex, dimensions, malformed syntax, exponent, 100×100, over-limit |
| `test_basic_operations` | Basic operations | Addition, subtraction, multiplication, transpose, identity, zero, rectangular, invalid dimensions |
| `test_advanced_operations` | Advanced operations | 1×1/2×2/3×3 determinants, pivoting, singular, inverse, power, division |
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
