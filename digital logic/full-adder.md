# Exercise 01 · 1-bit full adder

[Source and tests](full-adder.cpp) · [Run the tests](#run-the-tests) · [C++ cheat sheet](#c-cheat-sheet) · [Quiz](#quiz)

A full adder adds one column of binary digits. Its inputs are two bits, `a` and `b`, and the incoming carry `c_in`. Both adders in this exercise return **`{sum, carry}`**. When reading the result as a binary number, put the carry on the left.

For example, `1 + 1 + 0` gives the pair `{0, 1}`. That reads as `10₂`, or 2. Every row must satisfy the same equation.

**a + b + c_in = sum + 2 × carry**

## Run the tests

From the repository root, use a C++17 compiler. The quotes keep the space in the directory name intact.

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic "digital logic/full-adder.cpp" -o full-adder
./full-adder
```

A successful run prints `All tests passed!` and exits with status 0. On the first mismatch, the program prints the circuit, inputs, actual result and expected result, then exits with `EXIT_FAILURE`.

## From XOR to a half adder

XOR asks whether exactly one input is set. The expression `(a | b) & !(a & b)` checks that at least one input is set and rules out the case where both are set. A half adder uses XOR for the sum and AND for the carry.

| a | b | Sum (XOR) | Carry (AND) | Binary result |
| -: | -: | -: | -: | :-: |
| 0 | 0 | 0 | 0 | 00 |
| 0 | 1 | 1 | 0 | 01 |
| 1 | 0 | 1 | 0 | 01 |
| 1 | 1 | 0 | 1 | 10 |

## Two half adders make a full adder

```mermaid
flowchart TD
    A["a"] --> H1["Half adder 1"]
    B["b"] --> H1
    H1 -->|half_addition_1| H2["Half adder 2"]
    C["c_in"] --> H2
    H1 -->|carry_1| G["OR"]
    H2 -->|carry_2| G
    H2 --> S["Sum"]
    G --> K["Carry out"]
```

Two different inputs can produce the same result through different paths.

| Inputs (a, b, c_in) | First half adder (sum, carry) | Second half adder (sum, carry) | Binary result |
| :-: | :-: | :-: | :-: |
| 1, 1, 0 | 0, 1 | 0, 0 | 10 |
| 0, 1, 1 | 1, 0 | 0, 1 | 10 |

In the first row, `a + b` already produces a carry. In the second, adding `c_in` produces it. If the first half adder generates a carry, its sum must be zero. The second half adder then adds at most one to zero, so **both carries can never be set together**. OR captures either path.

### Full truth table

A quick way to reconstruct the table is to count the ones. The sum is 1 for an odd count. The carry is 1 for a count of two or more.

| a | b | c_in | Sum | Carry out | Binary result |
| -: | -: | -: | -: | -: | :-: |
| 0 | 0 | 0 | 0 | 0 | 00 |
| 0 | 0 | 1 | 1 | 0 | 01 |
| 0 | 1 | 0 | 1 | 0 | 01 |
| 0 | 1 | 1 | 0 | 1 | 10 |
| 1 | 0 | 0 | 1 | 0 | 01 |
| 1 | 0 | 1 | 0 | 1 | 10 |
| 1 | 1 | 0 | 0 | 1 | 10 |
| 1 | 1 | 1 | 1 | 1 | 11 |

## How the tests work

The three loops cover **16 cases**. Each compares the circuit with an independent C++ operation.

| Test | Cases | Expected value |
| --- | ---: | --- |
| `test_xor` | 4 | `a ^ b` |
| `test_half_adder` | 4 | `a + b` |
| `test_full_adder` | 8 | `a + b + c_in` |

**Unpack the inputs.** Each loop counter doubles as a binary input pattern. For `i = 5` (`101₂`), the masks `4 & i`, `2 & i` and `1 & i` produce 4, 0 and 1. Assigning them to `bool` gives `(1, 0, 1)`.

**Pack the output.** For that input the adder returns `{0, 1}`. The expression `(carry << 1) | sum` moves the carry into the twos place and puts the sum in the ones place. The result is 2, matching `1 + 0 + 1`.

## C++ cheat sheet

| Feature | What matters here |
| --- | --- |
| `bool` | Zero converts to false. Every other integer, including a negative one, converts to true. A Boolean parameter alone cannot reject 42. |
| `!` | Logical NOT returns a Boolean. Use it to invert a single truth value. |
| `~` | Bitwise NOT flips every bit after integer promotion. A Boolean operand becomes an `int` first. |
| `std::pair<bool, bool>` | Both adders return the sum first and the carry second. Include `<utility>` directly. |
| `auto [sum, carry]` | C++17 structured bindings assign names in the order of the pair. |
| `constexpr` | Allows compile-time evaluation for suitable inputs. An ordinary call can still run at runtime. |
| `[[nodiscard]]` | Encourages a compiler warning if the caller discards the result. The caller still has to act on a failure. |

### Why a temporary can break XOR

On a two’s-complement machine, `~true` is `-2` and `~false` is `-1`. Both convert to `true`. With `a = b = 1`, the order of operations matters.

| Expression | Result |
| --- | --- |
| `1 & !1` | 0 |
| `1 & ~1` | 0, because the low bit of −2 is clear |
| `1 & bool(~1)` | 1, because −2 converts to true before the AND |

The last expression loses the very bit the mask was supposed to inspect. Using `!` makes the intended single-bit inversion explicit.

## Quiz

<details>
<summary>Which input would catch a missing second carry path?</summary>

Try `(0, 1, 1)`. The first half adder returns `{1, 0}`. Only the second generates a carry. Dropping it changes the result from 2 to 0.

</details>

<details>
<summary>Would the tests catch replacing the final OR with XOR?</summary>

No. OR and XOR differ only when both inputs are 1. The two carry signals can never reach that combination, so the two gates behave identically here.

</details>

<details>
<summary>How could a failing test still produce a successful process exit?</summary>

Returning `EXIT_FAILURE` from a test only returns control to its caller. If `main()` ignores the return value, it can still print the success message and exit with zero. This program checks each result before continuing.

</details>
