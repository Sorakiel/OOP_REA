// https://leetcode.com/problems/my-calendar-i/
#include <iterator>
#include <map>

class MyCalendar {
    std::map<int, int> events;

public:
    bool book(int startTime, int endTime) {
        // Первая запись, которая начинается одновременно с новой или позже.
        auto next = events.lower_bound(startTime);
        if (next != events.end() && next->first < endTime) {
            return false;
        }
        // Записи уже упорядочены и не пересекаются. Из всех более ранних
        // событий только ближайшее может помешать новой записи.
        if (next != events.begin() && std::prev(next)->second > startTime) {
            return false;
        }
        events.emplace(startTime, endTime);
        return true;
    }
};

#ifndef ONLINE_JUDGE
#include <cassert>
#include <iostream>

int main() {
    MyCalendar calendar;
    assert(calendar.book(10, 20));
    assert(!calendar.book(15, 25));
    assert(calendar.book(20, 30));
    assert(!calendar.book(10, 12));
    assert(!calendar.book(5, 35));
    assert(calendar.book(0, 10));
    assert(calendar.book(40, 50));
    assert(!calendar.book(35, 41));
    assert(calendar.book(30, 40));
    std::cout << "729_calendar: OK\n";
}
#endif
