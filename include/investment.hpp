#pragma once
#include <vector>
namespace airgead {
struct Inputs { long double initial; long double monthly; long double annual_percent; int years; };
struct Year { int year; long double contributions; long double balance; long double interest; };
// Monthly contribution arrives before that month's interest is calculated.
std::vector<Year> project(const Inputs& inputs, bool include_monthly_deposits);
}
