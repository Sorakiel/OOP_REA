// https://leetcode.com/problems/number-of-recent-calls/
#include <queue>

class RecentCounter {
    std::queue<int> calls;

public:
    int ping(int t) {
        calls.push(t);
        // Время строго возрастает. Если вызов устарел сейчас, то ни в один
        // следующий интервал он уже не попадет. Саму левую границу оставляю.
        while (calls.front() < t - 3000) {
            calls.pop();
        }
        // Только что добавленный t точно остался, поэтому front() безопасен.
        return static_cast<int>(calls.size());
    }
};

#ifndef ONLINE_JUDGE
#include <cassert>
#include <iostream>

int main() {
    RecentCounter counter;
    assert(counter.ping(1) == 1);
    assert(counter.ping(100) == 2);
    assert(counter.ping(3001) == 3);
    assert(counter.ping(3002) == 3);
    assert(counter.ping(3100) == 4);
    assert(counter.ping(7000) == 1);
    std::cout << "933_recent_calls: OK\n";
}
#endif
