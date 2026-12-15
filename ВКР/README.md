# Сравнение производительности двух версий сайта

- [Первая модель](Первая_модель.md)
- [Доработанный пример на C++](main.cpp)
- [Выводы](Выводы.md)

В первой версии программы я сравнивал два открытия каталога на телефоне. Теперь для каждой версии сайта можно выбрать несколько посещений одной страницы с одним и тем же типом устройства, браузером и типом сети.

Для сравнения взял 75-й процентиль. Если отсортировать четыре замера по возрастанию, это будет третий замер. Чтобы найти его позицию в ряду любой длины, я умножаю число замеров на 0,75 и округляю вверх. В коде тот же результат получается, если вычесть из числа замеров его целую четверть.

## Пример с каталогом

На телефоне в Chrome по Wi-Fi получились такие результаты.

| Метрика | Версия 1.0 | Версия 1.1 | Ориентир |
|---|---:|---:|---:|
| LCP | 2100 мс | 2900 мс | ≤ 2500 мс |
| INP | 190 мс | 180 мс | ≤ 200 мс |
| CLS | 0,08 | 0,08 | ≤ 0,1 |

В версии 1.1 есть ещё четыре посещения с компьютера. Если объединить их с посещениями с телефона, ряд значений LCP в миллисекундах будет таким.

1100, 1200, 1300, 1500, 1800, **2000**, 2900, 3200.

Шестое значение укладывается в 2500 мс. Если оставить только телефоны, получается 1800, 2000, **2900**, 3200. Теперь видно, на каких устройствах стоит воспроизвести задержку. Для компьютера в примере нет замеров версии 1.0, поэтому сравнить версии на нём пока нельзя.

## Диаграмма классов

```mermaid
classDiagram
    direction TB
    class VisitLog {
        -vector~Visit~ visits
        +add(Visit)
        +select(WebPage, AppVersion, Conditions, Metric) vector~double~
    }
    class Visit {
        +WebPage page
        +AppVersion version
        +Conditions conditions
        +Measurement measurement
    }
    class WebPage {
        +string path
    }
    class AppVersion {
        +string number
    }
    class Conditions {
        +string device
        +string browser
        +string network
        +matches(Conditions) bool
    }
    class Measurement {
        +string time
        +int lcpMs
        +int inpMs
        +double cls
    }
    class Metric {
        <<abstract>>
        -string name
        -string unit
        -double limit
        +value(Measurement) double*
        +getName() string
        +getUnit() string
        +isGood(double) bool
    }
    class LcpMetric {
        +value(Measurement) double
    }
    class InpMetric {
        +value(Measurement) double
    }
    class ClsMetric {
        +value(Measurement) double
    }
    VisitLog "1" *-- "0..*" Visit
    Visit "0..*" --> "1" WebPage
    Visit "0..*" --> "1" AppVersion
    Visit "1" *-- "1" Conditions
    Visit "1" *-- "1" Measurement
    VisitLog ..> Metric : select
    Metric ..> Measurement : value
    Metric <|-- LcpMetric
    Metric <|-- InpMetric
    Metric <|-- ClsMetric
```

## Что изменилось в коде

Вместо одного значения LCP в Measurement хранятся три показателя за посещение. В примере все замеры заданы вручную и содержат все три значения. CLS измеряется без единиц, поэтому для него используется дробное число.

VisitLog хранит посещения и отбирает данные для сравнения. Проверку совпадения условий я вынес в Conditions. Если в дальнейшем понадобится учитывать версию браузера, достаточно дополнить эту структуру и её метод matches.

Какой показатель брать из замера, определяет метод value. При вызове через ссылку на Metric он работает по-разному для LcpMetric, InpMetric и ClsMetric. Здесь применён паттерн «Стратегия». Журнал зависит от общего интерфейса Metric (DIP). Расчёт процентиля вынесен в отдельную функцию, поэтому изменение способа расчёта не затронет хранение и отбор посещений (SRP).

У такого решения есть ограничение по принципу открытости и закрытости (OCP). Для показателя, который можно вычислить по имеющимся данным, достаточно добавить наследника Metric. Если браузер должен передавать ещё одно значение, придётся менять и Measurement.

## Запуск

Из папки ВКР можно собрать любой из примеров отдельно.

```sh
g++ -std=c++17 initial.cpp -o initial && ./initial
g++ -std=c++17 main.cpp -o main && ./main
```
