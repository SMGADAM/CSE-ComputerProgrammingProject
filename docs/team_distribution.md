# Team Distribution

Placeholders below can be adjusted for 4–6 students.

| Name | ID | Function/Class | Implementation Responsibility | Documentation Responsibility | Assumptions | Individual Test |
|---|---|---|---|---|---|---|
| [NAME] | [ID] | `Matrix` | Matrix storage, accessors, identity and zero matrices | Architecture Matrix section | Dynamic container and 100×100 limit | `test_basic_operations.cpp` |
| [NAME] | [ID] | `Parser` | Matrix and complex parsing, exponent validation | Complex syntax and input rules | Whitespace and syntax assumptions | `test_parser.cpp` |
| [NAME] | [ID] | Basic operations | Addition, subtraction, multiplication, transpose | Basic algorithm examples | No element-wise division | `test_basic_operations.cpp` |
| [NAME] | [ID] | Determinant/inverse | Gaussian elimination and Gauss-Jordan | Numerical and singularity assumptions | Partial pivoting and tolerance | `test_advanced_operations.cpp` |
| [NAME] | [ID] | Power/division/formatter/main | Exponentiation, division, output, integration | README and presentation | Format precision | `test_complex.cpp`, `test_formatter.cpp`, `test_integration.cpp` |

## Adjustment

A 4-member team can combine power/division with advanced operations. A 6-member team can split parser/formatter and give each member only one dedicated test executable.
