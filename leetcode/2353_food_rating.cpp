// https://leetcode.com/problems/design-a-food-rating-system/
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class FoodRatings {
    struct Food {
        std::string cuisine;
        int rating;
    };

    using Entry = std::pair<int, std::string>;
    std::unordered_map<std::string, Food> foods;
    std::unordered_map<std::string, std::set<Entry>> rankings;

public:
    FoodRatings(std::vector<std::string>& names, std::vector<std::string>& cuisines,
                std::vector<int>& ratings) {
        for (std::size_t i = 0; i < names.size(); ++i) {
            foods[names[i]] = {cuisines[i], ratings[i]};
            // set упорядочивает пары сначала по числу, потом по строке.
            // Меняю знак только у оценки, чтобы сохранить алфавитный порядок.
            rankings[cuisines[i]].emplace(-ratings[i], names[i]);
        }
    }

    void changeRating(std::string food, int newRating) {
        Food& item = foods.at(food);
        auto& ranking = rankings.at(item.cuisine);
        // Для удаления нужна старая оценка. Если сначала ее заменить,
        // в списке останутся две записи об одном и том же блюде.
        ranking.erase({-item.rating, food});
        item.rating = newRating;
        ranking.emplace(-newRating, food);
    }

    std::string highestRated(std::string cuisine) const {
        return rankings.at(cuisine).begin()->second;
    }
};

#ifndef ONLINE_JUDGE
#include <cassert>
#include <iostream>

int main() {
    std::vector<std::string> names{"pizza", "pasta", "ramen"};
    std::vector<std::string> cuisines{"italian", "italian", "japanese"};
    std::vector<int> ratings{9, 7, 10};
    FoodRatings menu(names, cuisines, ratings);
    assert(menu.highestRated("italian") == "pizza");
    menu.changeRating("pasta", 9);
    assert(menu.highestRated("italian") == "pasta");
    menu.changeRating("pizza", 11);
    assert(menu.highestRated("italian") == "pizza");
    menu.changeRating("pizza", 6);
    assert(menu.highestRated("italian") == "pasta");
    menu.changeRating("pasta", 9);
    assert(menu.highestRated("italian") == "pasta");
    assert(menu.highestRated("japanese") == "ramen");
    std::cout << "2353_food_rating: OK\n";
}
#endif
