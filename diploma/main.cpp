#include <algorithm>
#include <iostream>
#include <optional>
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

enum class MetricId { LCP, INP, CLS };

struct Metric {
    MetricId id;
    string unit;
    double limit;

    Metric(MetricId id, string unit, double limit)
        : id(id), unit(unit), limit(limit) {}

    Metric(MetricId id, double limit) : Metric(id, "", limit) {}

    string name() const {
        switch (id) {
            case MetricId::LCP: return "LCP";
            case MetricId::INP: return "INP";
            case MetricId::CLS: return "CLS";
        }
        throw invalid_argument("Неизвестная метрика");
    }

    bool isGood(double value) const {
        return value <= limit;
    }
};

struct Measurement {
    MetricId id;
    double value;
};

struct Visit {
    string page;
    string version;
    Conditions conditions;
    vector<Measurement> measurements;
};

class VisitLog {
private:
    vector<Visit> visits;

public:
    void add(const Visit& visit) {
        visits.push_back(visit);
    }

    vector<double> select(const string& page, const string& version,
                          const Metric& metric, optional<Conditions> conditions = nullopt) const {
        vector<double> values;
        for (const Visit& visit : visits) {
            if (visit.page != page || visit.version != version
                || (conditions && !visit.conditions.matches(*conditions))) {
                continue;
            }
            for (const Measurement& measurement : visit.measurements) {
                if (measurement.id == metric.id) {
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
    virtual string label() const = 0;
    virtual bool checkLimit() const { return false; }
    virtual ~Statistic() = default;
    virtual double calculate(vector<double> values) const = 0;
};

class Average : public Statistic {
public:
    string label() const override { return "Среднее"; }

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
    string label() const override { return "75-й процентиль"; }
    bool checkLimit() const override { return true; }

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
    string label;
    bool checkLimit;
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
    return {statistic.label(), statistic.checkLimit(),
            statistic.calculate(before), statistic.calculate(after)};
}

void printResult(const Metric& metric, const Comparison& result) {
    cout << result.label << " " << metric.name() << ": " << result.before << metric.unit
         << " -> " << result.after << metric.unit << ", " << result.change();
    if (result.checkLimit) {
        cout << (metric.isGood(result.after) ? ", в пределах нормы" : ", выше порога");
    }
    cout << '\n';
}

int main() {
    string catalog = "/catalog";
    string first = "1.0";
    string second = "1.1";
    Conditions phone = {"телефон", "Chrome", "Wi-Fi"};
    Conditions desktop = {"компьютер", "Chrome", "Wi-Fi"};
    Metric lcp(MetricId::LCP, " мс", 2500);
    Metric inp(MetricId::INP, " мс", 200);
    Metric cls(MetricId::CLS, 0.1);

    VisitLog log;
    log.add({catalog, first, phone, {{lcp.id, 2100}, {inp.id, 170}, {cls.id, 0.08}}});
    log.add({catalog, first, phone, {{lcp.id, 1800}, {inp.id, 150}, {cls.id, 0.06}}});
    log.add({catalog, first, phone, {{lcp.id, 2400}, {inp.id, 230}, {cls.id, 0.12}}});
    log.add({catalog, first, phone, {{lcp.id, 2000}, {inp.id, 190}, {cls.id, 0.05}}});

    log.add({catalog, second, phone, {{lcp.id, 2900}, {inp.id, 160}, {cls.id, 0.08}}});
    log.add({catalog, second, phone, {{lcp.id, 2000}, {inp.id, 140}, {cls.id, 0.04}}});
    log.add({catalog, second, phone, {{lcp.id, 1800}, {inp.id, 180}, {cls.id, 0.07}}});
    log.add({catalog, second, phone, {{lcp.id, 3200}, {inp.id, 210}, {cls.id, 0.11}}});

    log.add({catalog, second, desktop, {{lcp.id, 1200}, {inp.id, 90}, {cls.id, 0.02}}});
    log.add({catalog, second, desktop, {{lcp.id, 1500}, {inp.id, 80}, {cls.id, 0.03}}});
    log.add({catalog, second, desktop, {{lcp.id, 1100}, {inp.id, 70}, {cls.id, 0.04}}});
    log.add({catalog, second, desktop, {{lcp.id, 1300}, {inp.id, 90}, {cls.id, 0.01}}});

    Percentile75 p75;
    Average average;
    cout << catalog << ", " << phone.device << ", " << phone.browser
         << ", " << phone.network << ", версии " << first << " и " << second << '\n';
    for (const Metric& metric : {lcp, inp, cls}) {
        vector<double> before = log.select(catalog, first, metric, phone);
        vector<double> after = log.select(catalog, second, metric, phone);
        if (before.empty() || after.empty()) {
            cout << metric.name() << ": недостаточно данных для сравнения\n";
            continue;
        }
        printResult(metric, compare(before, after, p75));
        if (metric.id == lcp.id) {
            printResult(metric, compare(before, after, average));
        }
    }

    vector<double> all = log.select(catalog, second, lcp);
    if (!all.empty()) {
        cout << p75.label() << " " << lcp.name() << " для всех устройств в версии " << second
             << ": " << p75.calculate(all) << lcp.unit << '\n';
    }
    return 0;
}
