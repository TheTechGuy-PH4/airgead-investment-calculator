# Airgead Investment Growth Calculator

Compare how an initial investment grows **with and without additional monthly deposits**. This portable **C++17 console application** maintains Phillip Hogan's undergraduate CS210 Airgead Banking assignment and makes its calculation assumptions explicit.

The maintained version corrects a substantive error: the original monthly-deposit scenario started its balance at zero and omitted the initial investment. It also accepts fractional annual rates, validates inputs, separates calculation from presentation, and builds on Linux and Windows through CMake.

## Build and run

Requirements: a C++17 compiler, CMake 3.20 or later, and Python 3 for verification.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/airgead-growth --initial 1000 --monthly 100 --rate 6.5 --years 3
```

From a Visual Studio CMake build, use `build\Release\airgead-growth.exe`. Run without arguments for interactive prompts. `--help` explains the command-line options.

For spreadsheet-friendly output:

```bash
./build/airgead-growth --initial 1000 --monthly 100 --rate 6.5 --years 3 --csv
```

See an actual [text projection](docs/examples/projection.txt) and [CSV projection](docs/examples/projection.csv), captured from the maintained executable.

## Understand the inputs and results

| Value | Meaning in this project |
|---|---|
| Initial investment | Money present before the first month; included in both scenarios |
| Monthly deposit | Additional money contributed at the beginning of each month in the deposit scenario |
| Annual rate | A hypothetical nominal yearly percentage, divided by 12 for monthly interest |
| Years | Whole years to project; each contains 12 compounding steps |
| Total contributed | Initial investment plus deposits actually included in that scenario |
| Year-end balance | Contributions and accumulated interest at the end of that year |
| Interest this year | Interest earned during that year alone, excluding contributions and prior years' interest |

For a zero-rate example with an initial $1,000 and $100 monthly deposits, the deposit scenario ends year two at **$3,400**. Without monthly deposits it remains **$1,000**. This simple regression catches the historical omission of the initial balance.

## Calculation assumptions

Each month, the program adds that month's deposit, calculates interest on the resulting balance, and retains the interest for later months. A 6.5% nominal annual rate therefore uses `0.065 / 12` each month. Amounts are rounded to two decimals only when displayed; there is no monthly cent-rounding step.

The projection assumes a constant rate and contribution schedule. It does not model taxes, fees, inflation, withdrawals, market variability or the terms of a real financial product. It is an educational calculation, not a banking service or a prediction of actual returns.

Finite nonnegative amounts up to one trillion, rates up to 1,000%, and 1–1,000 whole years are accepted. Projections exceeding the supported balance range stop with an error before printing a partial table.

## Verification and preservation

Tests compare the monthly calculation with an independent closed-form result, check contribution timing and yearly interest, and exercise zero rates, zero deposits, invalid values, overflow, EOF and CSV output.

```bash
python3 scripts/audit_originals.py
```

All **29 original files**, including Visual Studio projects and historical build artifacts, remain byte-identical in [`archive/coursework/`](archive/coursework/). The maintained build compiles from `src/` and does not use those old binaries.

[Audit findings](docs/AUDIT_FINDINGS.md) · [Calculation reference](docs/CALCULATION.md) · [Validation](docs/VALIDATION.md) · [Class-to-maintained changes](docs/CLASS_TO_MAINTAINED_CHANGES.md)

Verified on Linux and Windows: [passing GitHub Actions run](https://github.com/TheTechGuy-PH4/Airgead-Banking-Project---CS210/actions/runs/52804847945).
