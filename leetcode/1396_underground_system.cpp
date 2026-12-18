// https://leetcode.com/problems/design-underground-system/
#include <map>
#include <string>
#include <unordered_map>
#include <utility>

class UndergroundSystem {
    struct Trip {
        std::string station;
        int time;
    };

    class Statistics {
        long long totalTime = 0;
        int count = 0;

    public:
        // Одно завершение поездки всегда меняет оба поля вместе.
        void addTrip(int duration) {
            totalTime += duration;
            ++count;
        }

        double average() const {
            return static_cast<double>(totalTime) / count;
        }
    };

    // У пассажира может быть одна текущая поездка. Для завершенных
    // поездок важна уже пара станций, причем направление имеет значение.
    std::unordered_map<int, Trip> active;
    std::map<std::pair<std::string, std::string>, Statistics> routes;

public:
    void checkIn(int id, std::string stationName, int t) {
        active[id] = {stationName, t};
    }

    void checkOut(int id, std::string stationName, int t) {
        const Trip& start = active.at(id);
        // Без & здесь изменилась бы только локальная копия статистики.
        Statistics& stats = routes[{start.station, stationName}];
        stats.addTrip(t - start.time);
        active.erase(id);
    }

    double getAverageTime(std::string startStation, std::string endStation) const {
        const Statistics& stats = routes.at({startStation, endStation});
        return stats.average();
    }
};

#ifndef ONLINE_JUDGE
#include <cassert>
#include <iostream>

int main() {
    UndergroundSystem metro;
    metro.checkIn(1, "A", 1);
    metro.checkIn(2, "A", 3);
    metro.checkOut(2, "B", 8);
    assert(metro.getAverageTime("A", "B") == 5.0);
    metro.checkOut(1, "B", 11);
    assert(metro.getAverageTime("A", "B") == 7.5);
    metro.checkIn(1, "B", 12);
    metro.checkOut(1, "A", 20);
    assert(metro.getAverageTime("B", "A") == 8.0);
    assert(metro.getAverageTime("A", "B") == 7.5);
    metro.checkIn(3, "A", 21);
    metro.checkOut(3, "B", 27);
    assert(metro.getAverageTime("A", "B") == 7.0);
    std::cout << "1396_underground_system: OK\n";
}
#endif
