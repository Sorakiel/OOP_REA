// https://leetcode.com/problems/seat-reservation-manager/
#include <functional>
#include <queue>
#include <vector>

class SeatManager {
    int nextSeat = 1;
    std::priority_queue<int, std::vector<int>, std::greater<int>> returned;

public:
    // По условию reserve вызывается только при наличии свободных мест.
    // Поэтому хранить верхнюю границу n для проверки не требуется.
    SeatManager(int /*n*/) {}

    int reserve() {
        // Все возвращенные номера меньше следующего еще не выданного.
        // Из них нужен минимальный, независимо от порядка возврата.
        if (returned.empty()) {
            return nextSeat++;
        }
        int seat = returned.top();
        returned.pop();
        return seat;
    }

    void unreserve(int seatNumber) {
        returned.push(seatNumber);
    }
};

#ifndef ONLINE_JUDGE
#include <cassert>
#include <iostream>

int main() {
    SeatManager seats(4);
    assert(seats.reserve() == 1);
    assert(seats.reserve() == 2);
    assert(seats.reserve() == 3);
    seats.unreserve(3);
    seats.unreserve(1);
    assert(seats.reserve() == 1);
    assert(seats.reserve() == 3);
    assert(seats.reserve() == 4);
    seats.unreserve(2);
    assert(seats.reserve() == 2);
    std::cout << "1845_seat_manager: OK\n";
}
#endif
