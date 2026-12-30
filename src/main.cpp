#include "investment.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

namespace {
long double number(const std::string& text) {
    std::size_t consumed = 0;
    const auto n = std::stold(text, &consumed);
    if (consumed != text.size() || !std::isfinite(n)) throw std::invalid_argument("Enter a complete finite number.");
    return n;
}
int years(const std::string& text) {
    const auto n = number(text);
    if (n < 1 || n > 1000 || std::floor(n) != n) throw std::invalid_argument("Years must be a whole number from 1 to 1000.");
    return static_cast<int>(n);
}
void report(const airgead::Inputs& inputs, bool csv) {
    // Compute both complete scenarios before printing, so overflow cannot produce a partial report.
    const auto without = airgead::project(inputs, false), with = airgead::project(inputs, true);
    if (csv) std::cout << "scenario,year,total_contributions,year_end_balance,interest_earned_this_year\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const bool deposits : {false, true}) {
        if (!csv) std::cout << "\n" << (deposits ? "WITH" : "WITHOUT") << " additional monthly deposits\nYear | Total contributed | Year-end balance | Interest this year\n";
        for (const auto& row : deposits ? with : without) {
            if (csv) std::cout << (deposits ? "with_deposits" : "without_deposits") << ',' << row.year << ',' << row.contributions << ',' << row.balance << ',' << row.interest << '\n';
            else std::cout << std::setw(4) << row.year << " | $" << row.contributions << " | $" << row.balance << " | $" << row.interest << '\n';
        }
    }
}
}
int main(int argc, char* argv[]) {
    try {
        if (argc > 1) {
            std::map<std::string, std::string> options; bool csv = false;
            for (int i = 1; i < argc; ++i) {
                const std::string arg = argv[i];
                if (arg == "--help") { std::cout << "airgead-growth --initial AMOUNT --monthly AMOUNT --rate PERCENT --years INTEGER [--csv]\nRun without arguments for interactive input.\n"; return 0; }
                if (arg == "--csv" && !csv) { csv = true; continue; }
                if ((arg != "--initial" && arg != "--monthly" && arg != "--rate" && arg != "--years") || i + 1 >= argc || options.count(arg))
                    throw std::invalid_argument("Unknown, repeated or incomplete argument. Use --help.");
                options[arg] = argv[++i];
            }
            if (options.size() != 4) throw std::invalid_argument("Supply initial amount, monthly deposit, annual rate and years.");
            report({number(options.at("--initial")), number(options.at("--monthly")), number(options.at("--rate")), years(options.at("--years"))}, csv);
            return 0;
        }
        std::cout << "Airgead investment growth calculator\nMonthly deposits arrive before monthly interest. Displayed amounts are rounded only for reporting.\n";
        std::string initial, monthly, rate, duration, again;
        while (true) {
            std::cout << "Initial investment: "; if (!std::getline(std::cin, initial)) break;
            std::cout << "Additional monthly deposit: "; if (!std::getline(std::cin, monthly)) break;
            std::cout << "Annual interest rate (%): "; if (!std::getline(std::cin, rate)) break;
            std::cout << "Whole years: "; if (!std::getline(std::cin, duration)) break;
            try { report({number(initial), number(monthly), number(rate), years(duration)}, false); }
            catch (const std::exception& error) { std::cout << "Error: " << error.what() << '\n'; }
            std::cout << "Calculate another scenario? [y/N]: ";
            if (!std::getline(std::cin, again) || (again != "y" && again != "Y")) break;
        }
    } catch (const std::exception& error) { std::cerr << "Error: " << error.what() << '\n'; return 2; }
}
