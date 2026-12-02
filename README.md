# Polynomial Addition in C

An introductory C program that demonstrates one way to store and compare terms of a two-variable polynomial. It reads two polynomials, checks every term of the first polynomial against every term of the second, and adds coefficients only when both exponents match.

> **Learning example:** This repository preserves the supplied program's behavior. It is not a complete general-purpose polynomial addition program; important limitations are listed below.

## Project overview

Each polynomial term is stored as three integers:

| Array column | Meaning | Example for `5x^2y^1` |
| --- | --- | --- |
| `term[i][0]` | Coefficient | `5` |
| `term[i][1]` | Power of `x` | `2` |
| `term[i][2]` | Power of `y` | `1` |

The program uses these fixed-size arrays:

| Array | Capacity | Purpose |
| --- | --- | --- |
| `p1[10][3]` | 10 terms | First input polynomial |
| `p2[10][3]` | 10 terms | Second input polynomial |
| `sum[20][3]` | 20 result rows | Matching terms and their coefficient sums |

For each `p1[i]`, the program checks every `p2[j]`. A result row is created only when:

```c
p1[i][1] == p2[j][1] && p1[i][2] == p2[j][2]
```

## Input format

1. Enter the number of terms in the first polynomial.
2. For each first-polynomial term, enter: `coefficient xPower yPower` on one line.
3. Repeat for the second polynomial.

For example, the line below represents `5x^2y^1`:

```text
5 2 1
```

## Compile and run (GCC)

Save the supplied program as `polynomial_addition.c`, then run:

```bash
gcc -Wall -Wextra -std=c11 polynomial_addition.c -o polynomial_addition
./polynomial_addition
```

On Windows Command Prompt, run the compiled program with:

```bat
polynomial_addition.exe
```

On Windows PowerShell, run:

```powershell
.\polynomial_addition.exe
```

## Example

This example deliberately includes unmatched terms. Only `x^2y^1` appears in both inputs, so it is the only term printed by this program.

```text
Enter number of terms in Polynomial 1: 3
Enter Coefficient xPower yPower
5 2 1
3 1 0
-2 0 3

Enter number of terms in Polynomial 2: 2
Enter Coefficient xPower yPower
4 2 1
6 0 0

Result Polynomial:
9x^2y^1
```


## Concepts used

- Two-dimensional arrays
- Array indexing
- Nested `for` loops
- Conditional comparison with `&&`
- Basic console input and output using `scanf` and `printf`
- Representing a polynomial as coefficient/exponent rows

## Complexity

The matching phase uses a nested loop: every one of `n1` terms is compared with every one of `n2` terms. Its time complexity is **O(n1 × n2)**. The three arrays use fixed-size storage.

## Current limitations

This program is a first implementation for learning array and loop concepts, not a fully correct polynomial adder.

- **Unmatched terms are omitted.** A term is printed only if an equal `(xPower, yPower)` pair is found in both inputs.
- **Duplicate input terms are not normalized.** Repeated exponent pairs within either polynomial are not combined first; repeated matches can create multiple output rows.
- **No bounds validation is performed.** Entering more than 10 terms for either input writes beyond `p1` or `p2`.
- **The result array can also overflow.** `sum` holds only 20 rows, but the nested-loop logic can find more than 20 matching pairs when duplicate terms are entered.
- **Input is assumed to be valid integers.** Failed or malformed input is not handled.
- **Zero-coefficient terms are still stored and printed** if their exponent pairs match.
- **Output formatting is basic.** It always prints terms in `coefficient x power y power` form, including powers of zero.

## Future improvements

1. Validate the number of terms before storing input.
2. Combine duplicate exponent pairs inside each input polynomial.
3. Preserve unmatched terms in the result.
4. Accumulate all matching terms into one result term instead of producing duplicate rows.
5. Skip zero-coefficient result terms.
6. Sort terms, or use a more suitable data structure, for clearer output and more efficient addition.
7. Improve formatting so expressions look like conventional polynomials.
