// https://leetcode.com/problems/design-circular-queue/
#include <vector>

class MyCircularQueue {
    std::vector<int> data;
    int capacity;
    int head = 0;
    int count = 0;

public:
    MyCircularQueue(int k) : data(k), capacity(k) {}

    bool enQueue(int value) {
        if (isFull()) {
            return false;
        }
        // head + count указывает на первое свободное место в очереди.
        // Остаток от деления возвращает индекс в пределы массива.
        data[(head + count) % capacity] = value;
        ++count;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) {
            return false;
        }
        // Старое значение можно оставить. Доступ к нему уже закрыт,
        // а при следующем обороте его заменит новый элемент.
        head = (head + 1) % capacity;
        --count;
        return true;
    }

    int Front() const {
        return isEmpty() ? -1 : data[head];
    }

    int Rear() const {
        return isEmpty() ? -1 : data[(head + count - 1) % capacity];
    }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
};

#ifndef ONLINE_JUDGE
#include <cassert>
#include <iostream>

int main() {
    MyCircularQueue q(3);
    assert(q.isEmpty() && q.Front() == -1 && q.Rear() == -1);
    assert(!q.deQueue());
    assert(q.enQueue(10) && q.enQueue(20) && q.enQueue(30));
    assert(q.isFull() && !q.enQueue(40));
    assert(q.deQueue() && q.enQueue(40));
    assert(q.Front() == 20 && q.Rear() == 40);
    assert(q.deQueue() && q.deQueue() && q.deQueue());
    assert(q.isEmpty());

    MyCircularQueue single(1);
    assert(single.enQueue(0) && single.isFull());
    assert(single.deQueue() && single.enQueue(5));
    assert(single.Front() == 5 && single.Rear() == 5);
    std::cout << "622_circular_queue: OK\n";
}
#endif
