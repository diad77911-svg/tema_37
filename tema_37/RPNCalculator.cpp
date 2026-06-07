#include "RPNCalculator.h"
#include "MyStack.h"
#include <sstream>
#include <stdexcept>
#include <cmath>

double evaluateRPN(const std::string& expression) {
    std::istringstream iss(expression);
    std::string token;
    MyStack<double> st;

    while (iss >> token) {
        if (token == "+" || token == "-" || token == "*") {
            if (st.isEmpty()) throw std::runtime_error("Invalid RPN: not enough operands");
            double b = st.top(); st.pop();
            if (st.isEmpty()) throw std::runtime_error("Invalid RPN: not enough operands");
            double a = st.top(); st.pop();

            double result;
            if (token == "+") result = a + b;
            else if (token == "-") result = a - b;
            else if (token == "*") result = a * b;
            else throw std::runtime_error("Unsupported operator");
            st.push(result);
        }
        else {
            try {
                double num = std::stod(token);
                st.push(num);
            }
            catch (...) {
                throw std::runtime_error("Invalid token: " + token);
            }
        }
    }

    if (st.isEmpty()) throw std::runtime_error("Empty expression");
    double finalResult = st.top();
    st.pop();
    if (!st.isEmpty()) throw std::runtime_error("Invalid RPN: too many operands");
    return finalResult;
}