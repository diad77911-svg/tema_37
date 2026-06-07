#include <iostream>
#include <vector>
#include "WebBrowser.h"
#include "RPNCalculator.h"

int main() {
    std::cout << "========== Task1: WebBrowser ==========\n";
    WebBrowser browser;

    browser.visit("google.com");
    browser.visit("github.com");
    browser.visit("stackoverflow.com");
    browser.showStatus();

    browser.back();
    browser.back();
    browser.showStatus();

    browser.forward();
    browser.showStatus();

    browser.visit("cppreference.com");
    browser.showStatus();

    std::cout << "\n========== Task 2: RPN Calculator ==========\n";

    std::vector<std::pair<std::string, double>> tests = {
        {"1 2 +", 3.0},
        {"1 2 3 * +", 7.0},
        {"2 3 + 3 1 - *", 10.0},
        {"5 1 2 + 4 * + 3 -", 14.0},
        {"3 4 * 2 5 + -", 5.0}
    };

    for (const auto& test : tests) {
        try {
            double result = evaluateRPN(test.first);
            std::cout << "Expression: \"" << test.first << "\" = " << result;
            if (std::abs(result - test.second) < 1e-9)
                std::cout << " ok\n";
            else
                std::cout << " (expected " << test.second << ")\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }

    return 0;
}