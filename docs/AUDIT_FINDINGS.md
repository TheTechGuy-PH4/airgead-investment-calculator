# Audit findings

| Original issue | Effect on the projection | Maintained correction |
|---|---|---|
| `PrintWithDeposit` initialized the accumulated balance to zero | The initial investment disappeared whenever monthly deposits were enabled | Both scenarios start from the same initial investment |
| Annual rate stored/read as an integer | Fractional rates could not be represented correctly | Finite decimal percentage input and long-double arithmetic |
| Input was unchecked | Failed extraction, negative values or invalid durations could produce unusable output | Complete numeric parsing, explicit bounds and overflow checks |
| `_getch` and `conio.h` | Required a Windows-specific console API | Portable line-based input and noninteractive arguments |
| Calculations embedded inside print functions | It was hard to verify numerical results independently | Pure projection function with structured annual records |
| Generated Visual Studio files and binaries mixed with active source | Repository contents obscured what should be compiled | Preserved archive and a clean CMake source build |

The monthly-deposit-before-interest convention is retained and documented. The omission of the initial investment is corrected, not presented as a performance improvement. The original Windows source has not been relabeled as successfully rerun in the maintained environment.
