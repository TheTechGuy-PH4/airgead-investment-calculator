#include "investment.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#define CHECK(x) do { if (!(x)) throw std::runtime_error("Check failed: " #x); } while (false)
void near(long double actual, long double expected) { CHECK(std::abs(actual-expected) < 1e-9L * std::max(1.0L,std::abs(expected))); }
int main() {
    try {
        const airgead::Inputs in{1000,100,6.5L,3};
        const auto a=airgead::project(in,false), b=airgead::project(in,true);
        const long double r=in.annual_percent/100/12, q=1+r;
        for (int i=0;i<3;++i) {
            const int n=(i+1)*12;
            near(a[i].balance,1000*std::pow(q,n));
            near(b[i].balance,1000*std::pow(q,n)+100*((std::pow(q,n)-1)/r)*q);
            near(b[i].contributions,1000+100*n);
            near(b[i].interest,b[i].balance-(i ? b[i-1].balance : 1000)-1200);
        }
        const auto zero=airgead::project({1000,100,0,2},true);
        near(zero[1].balance,3400); near(zero[1].interest,0);
        near(airgead::project({1000,0,6.5L,3},true).back().balance,a.back().balance);
        near(airgead::project({0,0,5,1},true)[0].balance,0);
        bool rejected=false;
        for (const auto invalid : {airgead::Inputs{-1,0,5,1},{0,-1,5,1},{0,0,-1,1},{0,0,5,0},{0,0,5,1001},{0,0,1001,1},{std::numeric_limits<long double>::infinity(),0,5,1},{0,0,std::numeric_limits<long double>::quiet_NaN(),1}}) {
            rejected=false; try { (void)airgead::project(invalid,true); } catch (const std::invalid_argument&) { rejected=true; } CHECK(rejected);
        }
        rejected=false;try { (void)airgead::project({1e12L,1e12L,1000,1000},true); } catch (const std::overflow_error&) { rejected=true; } CHECK(rejected);
        std::cout << "Independent closed-form, contribution timing, yearly interest, zero-rate and invalid-input checks passed.\n";
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
