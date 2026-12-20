# Объектно-ориентированное программирование

Практические работы за 4-й курс.

## [classwork](classwork/) - аудиторные работы

- [Application.cpp](classwork/Application.cpp) - односторонняя связь между заявкой и пользователем.
- [Balls.cpp](classwork/Balls.cpp) - двусторонняя связь между коробкой и мячами.

## [prototype](prototype/) - первые классы по теме ВКР

- [association.py](prototype/association.py) - передача замера LCP от браузера через сборщик метрик на сервер.
- [inheritance.py](prototype/inheritance.py) - наследование `LcpMeasurement` от `Measurement`.
- [polymorphism.py](prototype/polymorphism.py) - проверка LCP и INP через общий метод `is_good`.
- [association.cpp](prototype/association.cpp) - пустая заготовка.

## [diploma](diploma/) - модель предметной области ВКР

Тема ВКР - «Разработка программной системы мониторинга производительности клиентской части веб-приложений».

- [Описание_предметной_области.docx](diploma/Описание_предметной_области.docx) - исходное описание предметной области.
- [Первая_модель.md](diploma/Первая_модель.md) и [initial.cpp](diploma/initial.cpp) - сравнение времени загрузки основного содержимого страницы при двух посещениях.
- [README.md](diploma/README.md) и [main.cpp](diploma/main.cpp) - диаграмма классов и сравнение двух версий сайта по среднему значению и 75-му процентилю.
- [Выводы.md](diploma/Выводы.md) - результаты моделирования.

## [leetcode](leetcode/) - задачи на проектирование классов

Решено 8 задач. Условия, разбор решений и проверки собраны в [Leetcode.md](Leetcode.md).

### Easy

- [933. Number of Recent Calls](leetcode/933_recent_calls.cpp)
- [1603. Design Parking System](leetcode/1603_parking_system.cpp)

### Medium

- [622. Design Circular Queue](leetcode/622_circular_queue.cpp)
- [729. My Calendar I](leetcode/729_calendar.cpp)
- [1396. Design Underground System](leetcode/1396_underground_system.cpp)
- [1472. Design Browser History](leetcode/1472_browser_history.cpp)
- [1845. Seat Reservation Manager](leetcode/1845_seat_manager.cpp)
- [2353. Design a Food Rating System](leetcode/2353_food_rating.cpp)

## [computer_club](computer_club/) - бронирование компьютеров

Задача - распределить заявки на день между тремя компьютерами так, чтобы получить максимальную выручку.

- [README.md](computer_club/README.md) - условие, тарифы и пример расписания.
- [computer_club.cpp](computer_club/computer_club.cpp) - подбор совместимых заявок и расчет выручки.
