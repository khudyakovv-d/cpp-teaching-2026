#include "check.h"

#include <exception>
#include <iostream>
#include <stdexcept>

class Health {
public:
    int points() const { return points_; }

    void takeDamage(int amount) {
        if (amount < 0) {
            throw std::invalid_argument("damage must be non-negative");
        }
        points_ = amount >= points_ ? 0 : points_ - amount;
    }

    void heal(int amount) {
        if (amount < 0) {
            throw std::invalid_argument("healing must be non-negative");
        }
        points_ = amount >= 100 - points_ ? 100 : points_ + amount;
    }

private:
    int points_ = 100;
};

int main() {
    try {
        Health health;
        health.takeDamage(30);
        check(health.points() == 70, "damage must reduce health");
        std::cout << "after damage: " << health.points() << '\n';
        health.heal(50);
        check(health.points() == 100, "healing must respect the maximum");
        std::cout << "after healing: " << health.points() << '\n';
        health.takeDamage(150);
        check(health.points() == 0, "damage must not produce negative health");
        std::cout << "after lethal damage: " << health.points() << '\n';
        bool rejected = false;
        try {
            health.takeDamage(-10);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        check(rejected && health.points() == 0, "invalid damage must preserve health");
        std::cout << std::boolalpha << "negative damage rejected: " << rejected << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
