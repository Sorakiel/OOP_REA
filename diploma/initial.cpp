#include <iostream>
#include <string>
using namespace std;

struct WebPage {
    string path;
};

struct AppVersion {
    string number;
};

struct Measurement {
    int lcpMs;
    string time;
};

class Visit {
private:
    WebPage page;
    AppVersion version;
    string device;
    Measurement measurement;

public:
    Visit(WebPage page, AppVersion version, string device, Measurement measurement)
        : page(page), version(version), device(device), measurement(measurement) {}

    bool canCompare(const Visit& other) const {
        return page.path == other.page.path && device == other.device;
    }

    int getLcp() const {
        return measurement.lcpMs;
    }

    void print() const {
        cout << measurement.time << "  " << page.path << "  " << device
             << "  v" << version.number << "  LCP " << getLcp() << " мс\n";
    }
};

int main() {
    WebPage catalog = {"/catalog"};
    AppVersion first = {"1.0"};
    AppVersion second = {"1.1"};

    Visit before(catalog, first, "телефон", {2100, "10:15"});
    Visit after(catalog, second, "телефон", {2900, "11:20"});

    before.print();
    after.print();

    if (before.canCompare(after)) {
        cout << "Изменение LCP: " << after.getLcp() - before.getLcp() << " мс\n";
    } else {
        cout << "Разные страницы или устройства\n";
    }
    return 0;
}
