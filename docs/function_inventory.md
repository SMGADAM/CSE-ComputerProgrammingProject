# Function Inventory

| Name | Parameters | Return | Responsibility | File | Failure | Member Placeholder |
|---|---|---|---|---|---|---|
| `Matrix::Matrix` | rows, columns | constructor | Allocate initialized matrix | Matrix.cpp | none | Member 1 |
| `Matrix::rowCount` | none | int | Return row count | Matrix.cpp | none | Member 1 |
| `Matrix::columnCount` | none | int | Return column count | Matrix.cpp | none | Member 1 |
| `Matrix::at` | row, column | complex reference | Element access | Matrix.cpp | caller must validate bounds | Member 1 |
| `Matrix::identity` | size | Matrix | Construct identity matrix | Matrix.cpp | caller should validate size | Member 1 |
| `parseMatrix` | input, result | bool | Parse and validate matrix | Parser.cpp | malformed or oversized matrix | Member 2 |
| `parseComplex` | text, result | bool | Parse supported complex syntax | Parser.cpp | malformed token | Member 2 |
| `parsePositiveInteger` | text, result | bool | Parse positive exponent | Parser.cpp | zero, negative, fractional | Member 2 |
| `addMatrices` | first, second, result | bool | Add equal-size matrices | Operations.cpp | dimensions differ | Member 3 |
| `subtractMatrices` | first, second, result | bool | Subtract equal-size matrices | Operations.cpp | dimensions differ | Member 3 |
| `multiplyMatrices` | first, second, result | bool | Standard matrix multiplication | Operations.cpp | inner dimensions differ | Member 3 |
| `transposeMatrix` | matrix | Matrix | Ordinary transpose | Operations.cpp | none | Member 3 |
| `determinant` | matrix, result | bool | Gaussian elimination determinant | Operations.cpp | nonsquare or allocation failure | Member 4 |
| `inverseMatrix` | matrix, result | bool | Gauss-Jordan inverse | Operations.cpp | nonsquare or singular | Member 4 |
| `powerMatrix` | matrix, exponent, result | bool | Exponentiation by squaring | Operations.cpp | nonsquare or invalid exponent | Member 5 |
| `divideMatrices` | first, second, result | bool | A times inverse(B) | Operations.cpp | nonsquare, singular, incompatible | Member 5 |
| `formatComplex` | complex value | string | Format one complex number | Formatter.cpp | none | Member 5 |
| `formatMatrix` | matrix | string | Format required matrix syntax | Formatter.cpp | none | Member 5 |
| `main` | none | int | Read, dispatch, print, centralized ERROR | main.cpp | any invalid input or operation | Member 5 |
