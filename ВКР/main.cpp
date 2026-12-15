#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct WebPage {
    string path;
};

struct AppVersion {
    string number;
};

struct Conditions {
    string device;
    string browser;
    string network;

    bool matches(const Conditions& other) const {
        return device == other.device && browser == other.browser
            && network == other.network;
    }
};

struct Measurement {
    string time;
    int lcpMs;
    int inpMs;
    double cls;
};

struct Visit {
    WebPage page;
    AppVersion version;
    Conditions conditions;
    Measurement measurement;
};

class Metric {
private:
    string name;
    string unit;
    double limit;

protected:
    Metric(string name, string unit, double limit)
        : name(name), unit(unit), limit(limit) {}

public:
    virtual ~Metric() = default;
    virtual double value(const Measurement& measurement) const = 0;

    string getName() const { return name; }
    string getUnit() const { return unit; }

    bool isGood(double result) const {
        return result <= limit;
    }
};

class LcpMetric : public Metric {
public:
    LcpMetric() : Metric("LCP", " мс", 2500) {}

    double value(const Measurement& measurement) const override {
        return measurement.lcpMs;
    }
};

class InpMetric : public Metric {
public:
    InpMetric() : Metric("INP", " мс", 200) {}

    double value(const Measurement& measurement) const override {
        return measurement.inpMs;
    }
};

class ClsMetric : public Metric {
public:
    ClsMetric() : Metric("CLS", "", 0.1) {}

    double value(const Measurement& measurement) const override {
        return measurement.cls;
    }
};

class VisitLog {
private:
    vector<Visit> visits;

public:
    void add(const Visit& visit) {
        visits.push_back(visit);
    }

    vector<double> select(const WebPage& page, const AppVersion& version,
                          const Conditions& conditions, const Metric& metric) const {
        vector<double> values;
        for (const Visit& visit : visits) {
            if (visit.page.path == page.path && visit.version.number == version.number
                && visit.conditions.matches(conditions)) {
                values.push_back(metric.value(visit.measurement));
            }
        }
        return values;
    }
};

double percentile75(vector<double> values) {
    if (values.empty()) {
        throw invalid_argument("Нет замеров");
    }
    sort(values.begin(), values.end());
    // Отбрасываем верхнюю четверть с округлением числа отброшенных замеров вниз.
    size_t rank = values.size() - values.size() / 4;
    return values[rank - 1];
}

void compare(const VisitLog& log, const WebPage& page, const Conditions& conditions,
             const AppVersion& first, const AppVersion& second, const Metric& metric) {
    vector<double> before = log.select(page, first, conditions, metric);
    vector<double> after = log.select(page, second, conditions, metric);

    cout << metric.getName() << ": ";
    if (before.empty() || after.empty()) {
        cout << "недостаточно данных для сравнения\n";
        return;
    }

    double oldValue = percentile75(before);
    double newValue = percentile75(after);
    cout << oldValue << metric.getUnit() << " -> " << newValue << metric.getUnit();

    if (newValue > oldValue) {
        cout << ", ухудшение";
    } else if (newValue < oldValue) {
        cout << ", улучшение";
    } else {
        cout << ", без изменений";
    }

    if (metric.isGood(newValue)) {
        cout << ", в пределах нормы\n";
    } else {
        cout << ", выше порога\n";
    }
}

int main() {
    WebPage catalog = {"/catalog"};
    AppVersion first = {"1.0"};
    AppVersion second = {"1.1"};
    Conditions phone = {"телефон", "Chrome", "Wi-Fi"};
    Conditions desktop = {"компьютер", "Chrome", "Wi-Fi"};

    VisitLog log;
    // Время, LCP в мс, INP в мс, CLS
    log.add({catalog, first, phone, {"10:15", 2100, 170, 0.08}});
    log.add({catalog, first, phone, {"10:18", 1800, 150, 0.06}});
    log.add({catalog, first, phone, {"10:22", 2400, 230, 0.12}});
    log.add({catalog, first, phone, {"10:30", 2000, 190, 0.05}});

    log.add({catalog, second, phone, {"11:20", 2900, 160, 0.08}});
    log.add({catalog, second, phone, {"11:23", 2000, 140, 0.04}});
    log.add({catalog, second, phone, {"11:27", 1800, 180, 0.07}});
    log.add({catalog, second, phone, {"11:32", 3200, 210, 0.11}});

    log.add({catalog, second, desktop, {"11:21", 1200, 90, 0.02}});
    log.add({catalog, second, desktop, {"11:25", 1500, 80, 0.03}});
    log.add({catalog, second, desktop, {"11:26", 1100, 70, 0.04}});
    log.add({catalog, second, desktop, {"11:29", 1300, 90, 0.01}});

    LcpMetric lcp;
    InpMetric inp;
    ClsMetric cls;

    cout << catalog.path << ", " << phone.device << ", " << phone.browser
         << ", " << phone.network << ", версии " << first.number << " и " << second.number << '\n';
    cout << "75-й процентиль\n";
    compare(log, catalog, phone, first, second, lcp);
    compare(log, catalog, phone, first, second, inp);
    compare(log, catalog, phone, first, second, cls);
    return 0;
}
