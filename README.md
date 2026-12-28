# Matrix Operations Calculator

A modular C++ console application that reads real or complex matrices, performs mathematical operations, validates inputs, and prints results in matrix notation.

## 1. Features

- Matrices up to **100 × 100**.
- Real and complex elements.
- Addition, subtraction, multiplication, and division.
- Transpose, determinant, inverse, and positive integer powers.
- Input and dimension validation.
- Standardized output and `ERROR` handling.
- Modular C++ implementation.

## 2. Project structure

```text
CSE/
├── Matrix.h
├── Matrix.cpp
├── Parser.h
├── Parser.cpp
├── Operations.h
├── Operations.cpp
├── Formatter.h
├── Formatter.cpp
├── main.cpp
├── CMakeLists.txt
├── tests/
├── docs/
└── README.md
```

| Module | Header | Implementation | Responsibility |
| --- | --- | --- | --- |
| Matrix | `Matrix.h` | `Matrix.cpp` | Matrix data representation and access |
| Parser | `Parser.h` | `Parser.cpp` | Convert text input into matrix data and validate syntax |
| Operations | `Operations.h` | `Operations.cpp` | Perform mathematical calculations |
| Formatter | `Formatter.h` | `Formatter.cpp` | Convert results into output strings |
| Controller | — | `main.cpp` | Read input, select operations, handle errors, and print output |

## 3. Software architecture

The project is divided into four modules and a main controller. The file names below follow the actual VS Code project structure. The architecture represents module responsibilities and intended interactions; exact internal function calls are not verified from source code.

### Project files

```text
CSE/
├── Matrix.h / Matrix.cpp
├── Parser.h / Parser.cpp
├── Operations.h / Operations.cpp
├── Formatter.h / Formatter.cpp
├── main.cpp
├── CMakeLists.txt
├── tests/
└── docs/
```

### File and module architecture

```mermaid
flowchart TB
    MAIN["main.cpp<br/>Program controller"]

    subgraph MATRIX["Matrix module"]
        MH["Matrix.h<br/>Matrix declarations"]
        MC["Matrix.cpp<br/>Matrix implementation"]
        MH -.-> MC
    end

    subgraph PARSER["Parser module"]
        PH["Parser.h<br/>Parsing interface"]
        PC["Parser.cpp<br/>Parsing implementation"]
        PH -.-> PC
    end

    subgraph OPS["Operations module"]
        OH["Operations.h<br/>Operations interface"]
        OC["Operations.cpp<br/>Mathematical implementation"]
        OH -.-> OC
    end

    subgraph FORMAT["Formatter module"]
        FH["Formatter.h<br/>Formatting interface"]
        FC["Formatter.cpp<br/>Formatting implementation"]
        FH -.-> FC
    end

    MAIN -->|"#include"| MH
    MAIN -->|"#include"| PH
    MAIN -->|"#include"| OH
    MAIN -->|"#include"| FH

    PH -.->|"uses Matrix type"| MH
    OH -.->|"uses Matrix type"| MH
    FH -.->|"uses result types as needed"| MH

    CM["CMakeLists.txt<br/>Build configuration"]
    CM -.->|"builds"| MAIN
    CM -.->|"builds"| MC
    CM -.->|"builds"| PC
    CM -.->|"builds"| OC
    CM -.->|"builds"| FC
```

The `main.cpp` includes the four project headers shown in the provided editor screenshot. Header-to-source relationships and build connections represent the conventional role of these files, not verified line-by-line source dependencies.

### Runtime data flow

```mermaid
sequenceDiagram
    actor User
    participant Main as main.cpp
    participant Parser as Parser module
    participant Ops as Operations module
    participant Formatter as Formatter module

    User->>Main: Matrix input text
    Main->>Parser: Parse matrix text
    Parser-->>Main: Matrix data or parsing failure
    Main->>User: ERROR if input is invalid
    Note over Main: Read operator and required operands
    Main->>Ops: Execute selected operation
    Ops-->>Main: Matrix or scalar result, or failure
    Main->>Formatter: Format result when appropriate
    Formatter-->>Main: Formatted output
    Main-->>User: Result or ERROR
```

### Responsibilities and data exchanged

| Module | Files | Input | Output |
| --- | --- | --- | --- |
| Main | `main.cpp` | Console input | Operation requests and console output |
| Matrix | `Matrix.h`, `Matrix.cpp` | Matrix data | Matrix representation |
| Parser | `Parser.h`, `Parser.cpp` | Text input | Matrix or parsing failure |
| Operations | `Operations.h`, `Operations.cpp` | Matrix operands and operation parameters | Matrix or scalar result |
| Formatter | `Formatter.h`, `Formatter.cpp` | Result data | Formatted output string |
| Build system | `CMakeLists.txt` | Source files and build settings | Compiled program |

## 4. Supported operations

| Operator | Operation | Required operands | Validity condition | Result |
| --- | --- | --- | --- | --- |
| `+` | Addition | A, B | Same dimensions | Matrix |
| `-` | Subtraction | A, B | Same dimensions | Matrix |
| `*` | Multiplication | A, B | A columns = B rows | Matrix |
| `/` | Division | A, B | B is square and invertible; multiplication is compatible | Matrix |
| `^` | Power | A, n | A is square and n is a positive integer | Matrix |
| `T` | Transpose | A | Valid matrix | Matrix |
| `D` | Determinant | A | A is square | Scalar |
| `I` | Inverse | A | A is square and invertible | Matrix |

Matrix division is defined as:

```text
A / B = A × inverse(B)
```

## 5. Detailed program flowchart

```mermaid
flowchart TD
    START(["Start"]) --> READ_A["Read first matrix text"]
    READ_A --> PARSE_A["Parse first matrix using Parser"]
    PARSE_A --> VALID_A{"First matrix valid?"}
    VALID_A -->|"No"| ERROR["Print ERROR"]
    VALID_A -->|"Yes"| READ_OP["Read operator"]

    READ_OP --> CHECK_OP{"Supported operator?"}
    CHECK_OP -->|"No"| ERROR
    CHECK_OP -->|"Yes"| ROUTE{"Operation type"}

    ROUTE -->|"Addition / Subtraction / Multiplication / Division"| READ_B["Read second matrix text"]
    READ_B --> PARSE_B["Parse second matrix"]
    PARSE_B --> VALID_B{"Second matrix valid?"}
    VALID_B -->|"No"| ERROR
    VALID_B -->|"Yes"| CHECK_BIN["Validate dimensions and operation conditions"]
    CHECK_BIN -->|"Invalid"| ERROR
    CHECK_BIN -->|"Valid"| EXEC_BIN["Execute selected binary operation"]

    ROUTE -->|"Power"| READ_N["Read integer exponent"]
    READ_N --> VALID_N{"Positive integer and square matrix?"}
    VALID_N -->|"No"| ERROR
    VALID_N -->|"Yes"| EXEC_POWER["Execute matrix power"]

    ROUTE -->|"Transpose"| EXEC_T["Execute transpose"]

    ROUTE -->|"Determinant"| CHECK_D{"Matrix square?"}
    CHECK_D -->|"No"| ERROR
    CHECK_D -->|"Yes"| EXEC_D["Execute determinant"]

    ROUTE -->|"Inverse"| CHECK_I{"Square and invertible?"}
    CHECK_I -->|"No"| ERROR
    CHECK_I -->|"Yes"| EXEC_I["Execute inverse"]

    EXEC_BIN --> SUCCESS{"Calculation successful?"}
    EXEC_POWER --> SUCCESS
    EXEC_T --> SUCCESS
    EXEC_D --> SUCCESS
    EXEC_I --> SUCCESS

    SUCCESS -->|"No"| ERROR
    SUCCESS -->|"Yes"| FORMAT["Format matrix or scalar result"]
    FORMAT --> PRINT["Print result"]
    PRINT --> END(["End"])
    ERROR --> END
```

## 6. Operations module design

The following diagram describes the intended mathematical interface. Exact C++ function names and signatures depend on the source implementation.

```mermaid
flowchart TB
    MAIN["main.cpp"] -->|"operation request"| INTERFACE["Operations.h<br/>Public function declarations"]
    INTERFACE -.-> IMPL["Operations.cpp<br/>Function implementations"]

    IMPL --> BINARY["Binary operations"]
    IMPL --> UNARY["Unary operations"]
    IMPL --> POWER["Power operation"]

    BINARY --> ADD["Addition<br/>A, B → Matrix"]
    BINARY --> SUB["Subtraction<br/>A, B → Matrix"]
    BINARY --> MUL["Multiplication<br/>A, B → Matrix"]
    BINARY --> DIV["Division<br/>A, B → Matrix"]

    UNARY --> TRANS["Transpose<br/>A → Matrix"]
    UNARY --> DET["Determinant<br/>A → Scalar"]
    UNARY --> INV["Inverse<br/>A → Matrix"]

    POWER --> POW["Power<br/>A, n → Matrix"]

    MATRIX["Matrix type<br/>Matrix.h"] -.-> ADD
    MATRIX -.-> SUB
    MATRIX -.-> MUL
    MATRIX -.-> DIV
    MATRIX -.-> TRANS
    MATRIX -.-> DET
    MATRIX -.-> INV
    MATRIX -.-> POW
```

### Mathematical dependencies

```mermaid
flowchart LR
    DIV["Division A / B"] --> INV["Inverse of B"]
    INV --> PROD["Multiply A by inverse B"]
    POW["Power A to n"] --> REPEAT["Repeated matrix multiplication"]
    REPEAT --> MUL["Matrix multiplication"]
```

Division can reuse inverse and multiplication. Power can reuse multiplication, starting from an identity matrix. These are mathematical dependencies; the exact internal calls depend on the implementation.

## 7. Input and output format

### Matrix format

```text
[10 2.13 3;-5 0 4;16.5 1 8]
```

- Square brackets enclose the matrix.
- Spaces separate elements.
- Semicolons separate rows.
- All rows must contain the same number of elements.

### Example: addition

**Input**

```text
[1 2;3 4]
+
[5 6;7 8]
```

**Output**

```text
[6 8;10 12]
```

### Example: transpose

**Input**

```text
[1 2 3;4 5 6]
T
```

**Output**

```text
[1 4;2 5;3 6]
```

### Example: invalid dimensions

**Input**

```text
[1 2;3 4]
+
[5 6 7]
```

**Output**

```text
ERROR
```

## 8. Team members and contributions

| Student | Student ID | Code responsibility | Module / functions |
| --- | --- | --- | --- |
| Adam Abdou Mohamed | 2500144 | Matrix class, input parsing and validation, formatting, program integration, transpose and division | Matrix, Parser, Formatter, main and remaining operations |
| Ahmed Sayed Ahmed | 2500169 | Matrix subtraction and power | Subtraction and power |
| El motaz bellah amr elsayed | 2501171 | Matrix inverse | Inverse |
| Ahmed Hamdy Mohamed | 2500155 | Matrix determinant | Determinant |
| Omar alaa abdelftah | 2401254 | Matrix multiplication and addition | Multiplication and addition |

## 9. Build and run

### Requirements

- C++ compiler
- CMake
- Compatible build tool

### Build

```bash
cmake -S . -B build
cmake --build build
```

### Run

Execute the program generated in the build directory. The executable name and path depend on the project's CMake configuration and platform.

## 10. Error handling

The program prints exactly:

```text
ERROR
```

Invalid cases include:

- Incorrect matrix syntax.
- Inconsistent row lengths.
- Dimensions exceeding the supported limit.
- Unsupported operators.
- Incompatible dimensions.
- Non-square matrices for determinant, inverse, or power.
- Invalid or non-positive exponents.
- Singular matrices when inversion is required.

After an error, the program terminates.
#   C S E 2 3 1 s P r o j e c t  
 