// Компьютерный клуб. Из заявок на один день нужно выбрать совместимые бронирования с максимальной выручкой и распределить их по компьютерам.
#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

enum class Zone { Standard, VIP };

struct Request {
    std::string client;
    Zone zone;
    int start;
    int end;

    // Время храню в минутах от начала суток. Если один клиент заканчивает в 12:00, а другой начинает в 12:00, они могут занять один компьютер.
    bool overlaps(const Request& other) const {
        return start < other.end && other.start < end;
    }

    bool valid() const {
        return !client.empty() && start >= 10 * 60 && end <= 22 * 60 &&
               start < end && start % 30 == 0 && end % 30 == 0;
    }
};

// У тарифов одинаковый способ вызова, но разные правила расчета. Деструктор виртуальный, так как тариф хранится через указатель на базовый класс.
class Tariff {
public:
    virtual int price(int minutes) const = 0;
    virtual ~Tariff() = default;
};

class StandardTariff : public Tariff {
public:
    int price(int minutes) const override {
        return minutes / 30 * 60;
    }
};

class VipTariff : public Tariff {
public:
    int price(int minutes) const override {
        // За каждый полный час скидка 20 рублей. Например, за 90 минут получаем 3 * 110 - 20 = 310 рублей.
        return minutes / 30 * 110 - minutes / 60 * 20;
    }
};

class Computer {
    Zone zone;
    std::unique_ptr<Tariff> tariff;
    int freeFrom = 10 * 60;

public:
    explicit Computer(Zone category) : zone(category) {
        if (zone == Zone::VIP) tariff = std::make_unique<VipTariff>();
        else tariff = std::make_unique<StandardTariff>();
    }

    // Заявки рассматриваются по времени начала. Поэтому для проверки достаточно помнить, когда закончится последняя принятая бронь.
    bool available(const Request& request) const {
        return zone == request.zone && freeFrom <= request.start;
    }

    int cost(const Request& request) const {
        return tariff->price(request.end - request.start);
    }

    // При переборе понадобится вернуть старое расписание. Сохраняю прежнее время освобождения, чтобы не копировать весь компьютер.
    int reserveUntil(int end) {
        return std::exchange(freeFrom, end);
    }
};

struct Booking {
    Request request;
    int pc;
    int price;
};

struct Plan {
    int revenue = 0;
    std::vector<Booking> bookings;
};

class ComputerClub {
    std::vector<Computer> computers;
    std::vector<Request> requests;
    Plan current;
    Plan best;

    bool clientBusy(const Request& request) const {
        // Даже на разных компьютерах один человек не может играть одновременно. Проверяю только те заявки, которые вошли в текущий вариант расписания.
        for (const auto& booking : current.bookings) {
            const Request& other = booking.request;
            if (other.client == request.client && other.overlaps(request)) return true;
        }
        return false;
    }

    void search(std::size_t index) {
        if (index == requests.size()) {
            // При одинаковой выручке стараюсь обслужить больше заявок. Здесь нужна копия, так как current изменится при возврате из рекурсии.
            if (current.revenue > best.revenue ||
                (current.revenue == best.revenue && current.bookings.size() > best.bookings.size())) {
                best = current;
            }
            return;
        }

        const Request& request = requests[index];
        if (!clientBusy(request)) {
            for (std::size_t i = 0; i < computers.size(); ++i) {
                Computer& pc = computers[i];
                if (!pc.available(request)) continue;

                // Сначала проверяю вариант, в котором принимаю заявку.
                int previousEnd = pc.reserveUntil(request.end);
                int price = pc.cost(request);
                current.bookings.push_back({request, static_cast<int>(i) + 1, price});
                current.revenue += price;
                search(index + 1);

                // После возврата отменяю все три изменения. Иначе следующая ветка получит занятый компьютер или лишнюю сумму в выручке.
                current.revenue -= price;
                current.bookings.pop_back();
                pc.reserveUntil(previousEnd);

                // Свободные ПК одной категории равнозначны. Все следующие заявки начинаются не раньше текущей, поэтому перестановка номеров свободных ПК уже не повлияет на выручку.
                break;
            }
        }

        // Отказ рассматриваю даже при наличии места. Короткая бронь может помешать более выгодной заявке, которая начнется позже.
        search(index + 1);
    }

public:
    ComputerClub() {
        computers.emplace_back(Zone::Standard);
        computers.emplace_back(Zone::Standard);
        computers.emplace_back(Zone::VIP);
    }

    bool add(const Request& request) {
        if (!request.valid()) return false;
        requests.push_back(request);
        return true;
    }

    Plan calculate() {
        // Для одинакового времени начала сохраняю порядок подачи заявок.
        std::stable_sort(requests.begin(), requests.end(), [](const Request& a, const Request& b) {
            return a.start < b.start;
        });
        best = {};
        search(0);
        return best;
    }
};

std::string timeText(int minutes) {
    return std::to_string(minutes / 60) + (minutes % 60 == 0 ? ":00" : ":30");
}

void printPlan(const Plan& plan) {
    for (const auto& booking : plan.bookings) {
        const Request& r = booking.request;
        std::cout << "ПК " << booking.pc << "  " << timeText(r.start) << "–"
                  << timeText(r.end) << "  " << r.client << "  " << booking.price << " руб.\n";
    }
    std::cout << "Выручка: " << plan.revenue << " руб.\n";
}

int main() {
    ComputerClub club;
    // Если принять обе первые заявки, свободных стандартных ПК до 12:00 не будет. Выгоднее оставить один ПК свободным до прихода Олега в 10:30.
    club.add({"Антон", Zone::Standard, 600, 720});
    club.add({"Ира", Zone::Standard, 600, 720});
    club.add({"Олег", Zone::Standard, 630, 810});
    club.add({"Маша", Zone::Standard, 720, 780});

    // Олег подал две пересекающиеся заявки в разных категориях. На VIP также претендует Лена, а после нее приходит Саша.
    club.add({"Олег", Zone::VIP, 660, 720});
    club.add({"Лена", Zone::VIP, 660, 750});
    club.add({"Саша", Zone::VIP, 750, 810});

    Plan plan = club.calculate();
    printPlan(plan);
    assert(plan.revenue == 1230 && plan.bookings.size() == 5);
}
