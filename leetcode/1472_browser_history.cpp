// https://leetcode.com/problems/design-browser-history/
#include <algorithm>
#include <string>
#include <vector>

// Через общий интерфейс можно проверить обе реализации одним сценарием.
class History {
public:
    virtual void visit(std::string url) = 0;
    virtual std::string back(int steps) = 0;
    virtual std::string forward(int steps) = 0;
    virtual ~History() = default;
};

class BrowserHistory : public History {
    std::vector<std::string> pages;
    int current = 0;

public:
    BrowserHistory(std::string homepage) : pages{homepage} {}

    void visit(std::string url) override {
        // После back() старые страницы впереди еще нужны для forward().
        // Удалить их можно только сейчас. Саму текущую страницу сохраняю.
        pages.resize(current + 1);
        pages.push_back(url);
        ++current;
    }

    std::string back(int steps) override {
        current = std::max(0, current - steps);
        return pages[current];
    }

    std::string forward(int steps) override {
        int last = static_cast<int>(pages.size()) - 1;
        current = std::min(last, current + steps);
        return pages[current];
    }
};

#ifndef ONLINE_JUDGE
#include <cassert>
#include <iostream>

#include <stack>

// Вторая реализация для сравнения. В past сверху лежит текущая страница,
// в future — ближайшая страница, на которую можно перейти вперед.
class StackHistory : public History {
    std::stack<std::string> past;
    std::stack<std::string> future;

public:
    StackHistory(std::string homepage) {
        past.push(homepage);
    }

    void visit(std::string url) override {
        future = {};
        past.push(url);
    }

    std::string back(int steps) override {
        while (steps > 0 && past.size() > 1) {
            future.push(past.top());
            past.pop();
            --steps;
        }
        return past.top();
    }

    std::string forward(int steps) override {
        while (steps > 0 && !future.empty()) {
            past.push(future.top());
            future.pop();
            --steps;
        }
        return past.top();
    }
};

void checkHistory(History& browser) {
    assert(browser.back(4) == "home");
    browser.visit("mail");
    browser.visit("news");
    assert(browser.back(1) == "mail");
    assert(browser.forward(8) == "news");
    assert(browser.back(1) == "mail");
    browser.visit("shop");
    assert(browser.forward(1) == "shop");
    browser.visit("shop");
    assert(browser.back(2) == "mail");
    assert(browser.back(10) == "home");
    assert(browser.forward(10) == "shop");
    assert(browser.back(3) == "home");
    assert(browser.forward(1) == "mail");
    browser.visit("blog");
    assert(browser.forward(3) == "blog");
}

int main() {
    BrowserHistory indexed("home");
    StackHistory stacked("home");
    checkHistory(indexed);
    checkHistory(stacked);
    std::cout << "1472_browser_history: OK\n";
}
#endif
