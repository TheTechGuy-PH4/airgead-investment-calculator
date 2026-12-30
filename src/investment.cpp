#include "investment.hpp"
#include <cmath>
#include <stdexcept>
namespace airgead {
std::vector<Year> project(const Inputs& in, bool deposits) {
    for (const auto value : {in.initial, in.monthly, in.annual_percent})
        if (!std::isfinite(value) || value < 0) throw std::invalid_argument("Amounts and annual rate must be finite and nonnegative.");
    if (in.initial > 1e12L || in.monthly > 1e12L || in.annual_percent > 1000 || in.years < 1 || in.years > 1000)
        throw std::invalid_argument("Use amounts up to 1 trillion, rates up to 1000%, and 1–1000 whole years.");
    const long double monthly = deposits ? in.monthly : 0;
    const long double rate = in.annual_percent / 100 / 12;
    long double balance = in.initial, contributions = in.initial;
    std::vector<Year> years;
    for (int year = 1; year <= in.years; ++year) {
        long double earned = 0;
        for (int month = 0; month < 12; ++month) {
            balance += monthly; contributions += monthly;
            const long double interest = balance * rate;
            balance += interest; earned += interest;
            if (!std::isfinite(balance) || balance > 1e100L) throw std::overflow_error("Projection exceeds the supported balance range.");
        }
        years.push_back({year, contributions, balance, earned});
    }
    return years;
}
}
