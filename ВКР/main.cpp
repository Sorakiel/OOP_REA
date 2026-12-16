#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct Conditions {
    string device;
    string browser;
    string network;

    bool matches(const Conditions& other) const {
        return device == other.device && browser == other.browser
            && network == other.network;
    }
};

struct Metric {
    string name;
    string unit;
    double limit;

    Metric(string name, string unit, double limit)
        : name(name), unit(unit), limit(limit) {}

    Metric(string name, double limit) : Metric(name, "", limit) {}

    bool isGood(double value) const {
        return value <= limit;
    }
};

struct Measurement {
    string name;
    double value;
};

struct Visit {
    string page;
    string version;
    Conditions conditions;
    string time;
    vector<Measurement> measurements;
};

class VisitLog {
private:
    vector<Visit> visits;

public:
    void add(const Visit& visit) {
        visits.push_back(visit);
    }

    VisitLog filter(const Conditions& conditions) const {
        VisitLog result;
        for (const Visit& visit : visits) {
            if (visit.conditions.matches(conditions)) {
                result.add(visit);
            }
        }
        return result;
    }

    vector<double> select(const string& page, const string& version,
                          const Metric& metric) const {
        vector<double> values;
        for (const Visit& visit : visits) {
            if (visit.page != page || visit.version != version) {
                continue;
            }
            for (const Measurement& measurement : visit.measurements) {
                if (measurement.name == metric.name) {
                    values.push_back(measurement.value);
                    break;
                }
            }
        }
        return values;
    }
};

class Statistic {
public:
    virtual ~Statistic() = default;
    virtual double calculate(vector<double> values) const = 0;
};

class Average : public Statistic {
public:
    double calculate(vector<double> values) const override {
        if (values.empty()) {
            throw invalid_argument("Нет замеров");
        }
        double sum = 0;
        for (double value : values) {
            sum += value;
        }
        return sum / static_cast<double>(values.size());
    }
};

class Percentile75 : public Statistic {
public:
    double calculate(vector<double> values) const override {
        if (values.empty()) {
            throw invalid_argument("Нет замеров");
        }
        sort(values.begin(), values.end());
        // Вычитаем целую четверть, чтобы округлить позицию вверх.
        size_t rank = values.size() - values.size() / 4;
        return values[rank - 1];
    }
};

struct Comparison {
    double before;
    double after;

    string change() const {
        if (after > before) {
            return "ухудшение";
        }
        if (after < before) {
            return "улучшение";
        }
        return "без изменений";
    }
};

Comparison compare(const vector<double>& before, const vector<double>& after,
                   const Statistic& statistic) {
    return {statistic.calculate(before), statistic.calculate(after)};
}

void printResult(const Metric& metric, const Comparison& result) {
    cout << "75-й процентиль " << metric.name << ": " << result.before << metric.unit
         << " -> " << result.after << metric.unit << ", " << result.change();
    if (metric.isGood(result.after)) {
        cout << ", в пределах нормы\n";
    } else {
        cout << ", выше порога\n";
    }
}

int main() {
    string catalog = "/catalog";
    string first = "1.0";
    string second = "1.1";
    Conditions phone = {"телефон", "Chrome", "Wi-Fi"};
    Conditions desktop = {"компьютер", "Chrome", "Wi-Fi"};
    Metric lcp("LCP", " мс", 2500);
    Metric inp("INP", " мс", 200);
    Metric cls("CLS", 0.1);

    VisitLog log;
    log.add({catalog, first, phone, "10:15", {{lcp.name, 2100}, {inp.name, 170}, {cls.name, 0.08}}});
    log.add({catalog, first, phone, "10:18", {{lcp.name, 1800}, {inp.name, 150}, {cls.name, 0.06}}});
    log.add({catalog, first, phone, "10:22", {{lcp.name, 2400}, {inp.name, 230}, {cls.name, 0.12}}});
    log.add({catalog, first, phone, "10:30", {{lcp.name, 2000}, {inp.name, 190}, {cls.name, 0.05}}});

    log.add({catalog, second, phone, "11:20", {{lcp.name, 2900}, {inp.name, 160}, {cls.name, 0.08}}});
    log.add({catalog, second, phone, "11:23", {{lcp.name, 2000}, {inp.name, 140}, {cls.name, 0.04}}});
    log.add({catalog, second, phone, "11:27", {{lcp.name, 1800}, {inp.name, 180}, {cls.name, 0.07}}});
    log.add({catalog, second, phone, "11:32", {{lcp.name, 3200}, {inp.name, 210}, {cls.name, 0.11}}});

    log.add({catalog, second, desktop, "11:21", {{lcp.name, 1200}, {inp.name, 90}, {cls.name, 0.02}}});
    log.add({catalog, second, desktop, "11:25", {{lcp.name, 1500}, {inp.name, 80}, {cls.name, 0.03}}});
    log.add({catalog, second, desktop, "11:26", {{lcp.name, 1100}, {inp.name, 70}, {cls.name, 0.04}}});
    log.add({catalog, second, desktop, "11:29", {{lcp.name, 1300}, {inp.name, 90}, {cls.name, 0.01}}});

    VisitLog mobile = log.filter(phone);
    Percentile75 p75;
    Average average;
    cout << catalog << ", " << phone.device << ", " << phone.browser
         << ", " << phone.network << ", версии " << first << " и " << second << '\n';
    for (const Metric& metric : {lcp, inp, cls}) {
        vector<double> before = mobile.select(catalog, first, metric);
        vector<double> after = mobile.select(catalog, second, metric);
        if (before.empty() || after.empty()) {
            cout << metric.name << ": недостаточно данных для сравнения\n";
            continue;
        }
        printResult(metric, compare(before, after, p75));
        if (metric.name == lcp.name) {
            Comparison mean = compare(before, after, average);
            cout << "Среднее LCP: " << mean.before << " мс -> " << mean.after << " мс\n";
        }
    }

    vector<double> all = log.select(catalog, second, lcp);
    if (!all.empty()) {
        cout << "75-й процентиль LCP для всех устройств в версии " << second
             << ": " << p75.calculate(all) << " мс\n";
    }
    return 0;
}
