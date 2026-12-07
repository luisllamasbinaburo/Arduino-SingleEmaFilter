#include <SingleEMAFilterLib.h>
#include <SingleEMAFilterLib.h>
#include <cmath>
#include <iostream>
#include <cstdlib>

void check(bool value, const char* message) {
    if (!value) { std::cerr << message << '\n'; std::exit(1); }
}
int main() {
    SingleEMAFilter<double> filter(0.25);
    check(filter.GetLowPass() == 0 && filter.GetHighPass() == 0, "Local state must start at zero");
    check(filter.AddValue(100) == 25, "First low-pass sample");
    check(filter.GetHighPass() == 75, "First high-pass sample");
    check(filter.AddValue(100) == 43.75, "Second low-pass sample");
    check(filter.GetHighPass() == 56.25, "Second high-pass sample");
    SingleEMAFilter<int> integer(0.25);
    check(integer.AddValue(7) == 1, "Integer result truncates toward zero");
    check(integer.GetHighPass() == 6, "Integer residual");
    SingleEMAFilter<float> floatFilter(0.5);
    check(std::fabs(floatFilter.AddValue(1.5f) - 0.75f) < 0.00001f, "Fractional inputs survive");
    SingleEMAFilter<int> frozen(0), direct(1);
    check(frozen.AddValue(100) == 0, "alpha zero freezes zero state");
    check(direct.AddValue(-42) == -42 && direct.GetHighPass() == 0, "alpha one follows input");
    std::cout << "All filter regressions passed\n";
}
