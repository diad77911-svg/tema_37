#include "WebBrowser.h"
#include <iostream>

void WebBrowser::visit(const std::string& url) {
    history.push(url);
    while (!forwardStack.isEmpty())
        forwardStack.pop();
    std::cout << "Visited: " << url << std::endl;
}

std::string WebBrowser::back() {
    if (history.isEmpty()) {
        std::cout << "No history to go back.\n";
        return "";
    }
  
    std::string current = history.top();
    history.pop();

    if (history.isEmpty()) {
        history.push(current);
        std::cout << "Cannot go back – only one page in history.\n";
        return "";
    }

    forwardStack.push(current);
    std::string prev = history.top();
    std::cout << "Back to: " << prev << std::endl;
    return prev;
}

std::string WebBrowser::forward() {
    if (forwardStack.isEmpty()) {
        std::cout << "No forward history.\n";
        return "";
    }
    std::string next = forwardStack.top();
    forwardStack.pop();
    history.push(next);
    std::cout << "Forward to: " << next << std::endl;
    return next;
}

void WebBrowser::showStatus() const {
    std::cout << "\n--- Browser Status ---\n";
    std::cout << "History stack:\n";
    history.show();
    std::cout << "Forward stack:\n";
    forwardStack.show();
    std::cout << "----------------------\n";
}