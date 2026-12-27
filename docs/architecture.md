# Software Architecture

## Execution Flow

```mermaid
flowchart TD
    A[Start] --> B[Read first matrix]
    B --> C[Parse and validate matrix]
    C --> D[Read operator]
    D --> E[Determine required operands]
    E --> F[Read second matrix or exponent]
    F --> G[Parse and validate operand]
    G --> H[Validate dimensions and constraints]
    H --> I[Execute operation]
    I --> J[Format result]
    J --> K[Print result]

    C -->|Failure| X[Print ERROR]
    D -->|Unknown operator| X
    G -->|Failure| X
    H -->|Invalid dimensions or exponent| X
    I -->|Singular or operation failure| X
    X --> Y[End]
    K --> Y
```

## Class and Module Diagram

```mermaid
classDiagram
    class Matrix {
        -int rows
        -int columns
        -vector~vector~complex~double~~~ elements
        +Matrix()
        +Matrix(int rows, int columns)
        +rowCount() int
        +columnCount() int
        +at(int row, int column) complex~double~&
        +zero(int rows, int columns) Matrix
        +identity(int size) Matrix
    }

    class Parser {
        +parseMatrix(string input, Matrix result) bool
        +parseComplex(string text, complex~double~ result) bool
        +parsePositiveInteger(string text, int result) bool
    }

    class Operations {
        +addMatrices(Matrix first, Matrix second, Matrix result) bool
        +subtractMatrices(Matrix first, Matrix second, Matrix result) bool
        +multiplyMatrices(Matrix first, Matrix second, Matrix result) bool
        +powerMatrix(Matrix matrix, int exponent, Matrix result) bool
        +transposeMatrix(Matrix matrix) Matrix
        +determinant(Matrix matrix, complex~double~ result) bool
        +inverseMatrix(Matrix matrix, Matrix result) bool
        +divideMatrices(Matrix first, Matrix second, Matrix result) bool
    }

    class Formatter {
        +formatComplex(complex~double~ value) string
        +formatMatrix(Matrix matrix) string
    }

    class main {
        +main() int
    }

    main --> Parser : parse input
    main --> Operations : dispatch operations
    main --> Formatter : format output
    Parser --> Matrix : create matrix
    Operations --> Matrix : read and create matrices
    Formatter --> Matrix : format matrix
```

## Function Inventory Summary

| Function | Input | Return | Responsibility |
|---|---|---|---|
| `parseMatrix` | text, Matrix reference | bool | Validate syntax and construct matrix |
| `parseComplex` | text, complex reference | bool | Parse supported complex forms |
| `parsePositiveInteger` | text, int reference | bool | Validate exponent |
| `addMatrices` | two matrices | bool + result | Matrix addition |
| `subtractMatrices` | two matrices | bool + result | Matrix subtraction |
| `multiplyMatrices` | two matrices | bool + result | Matrix multiplication |
| `powerMatrix` | matrix, exponent | bool + result | Binary exponentiation |
| `transposeMatrix` | matrix | Matrix | Ordinary transpose |
| `determinant` | matrix | bool + complex value | Gaussian elimination |
| `inverseMatrix` | matrix | bool + result | Gauss-Jordan elimination |
| `divideMatrices` | two matrices | bool + result | Multiply by inverse of divisor |
| `formatMatrix` | matrix | string | Produce required brackets and separators |
