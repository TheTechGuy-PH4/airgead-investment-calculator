# Calculation reference

At the start of a projection the balance equals the initial investment. For each month:

1. Add the additional monthly deposit if that scenario includes it.
2. Multiply the new balance by the nominal annual percentage divided by 100 and then by 12.
3. Add that month's interest to the balance and to the current year's earned-interest total.

At year end, record the balance, total money contributed so far and interest earned in that year. Reset only the yearly interest counter. The balance continues into the next year.

For independent verification, let P be the initial balance, D the beginning-of-month deposit, r the monthly rate, q = 1 + r, and n the number of months. When r is nonzero, the expected balance is `P*q^n + D*q*(q^n - 1)/r`. With no monthly deposits, D is zero. When r is zero, the result is simply `P + n*D`.

The C++ tests use this closed-form result as a separate check of the month-by-month implementation. Comparisons allow a small relative floating-point tolerance; the application does not claim exact decimal accounting. Linux extended precision and Windows double-equivalent `long double` can differ in very low-order digits, so both platforms are checked.
