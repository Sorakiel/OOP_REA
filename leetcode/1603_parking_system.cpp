// https://leetcode.com/problems/design-parking-system/
#include <array>

class ParkingSystem {
    // Индекс 0 оставил пустым, чтобы тип машины совпадал с индексом.
    std::array<int, 4> freePlaces;

public:
    ParkingSystem(int big, int medium, int small)
        : freePlaces{0, big, medium, small} {}

    bool addCar(int carType) {
        // По условию маленькая машина тоже занимает только свое место.
        // Сначала проверяю остаток, иначе при отказах он уйдет в минус.
        if (freePlaces[carType] == 0) {
            return false;
        }
        --freePlaces[carType];
        return true;
    }
};

#ifndef ONLINE_JUDGE
#include <cassert>
#include <iostream>

int main() {
    ParkingSystem parking(1, 2, 0);
    assert(parking.addCar(1));
    assert(!parking.addCar(1));
    assert(!parking.addCar(3));
    assert(!parking.addCar(3));
    assert(parking.addCar(2));
    assert(parking.addCar(2));
    assert(!parking.addCar(2));

    ParkingSystem other(0, 0, 1);
    assert(other.addCar(3));
    assert(!other.addCar(3));
    std::cout << "1603_parking_system: OK\n";
}
#endif
