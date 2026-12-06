#include "delivery.h"
#include "../check.h"

#include <exception>
#include <iostream>
#include <stdexcept>

int main() {
    try {
        check(deliveryFee(0) == 200, "base fee must be charged");
        check(deliveryFee(10) == 500, "distance fee must be added");
        bool rejected = false;
        try {
            deliveryFee(-1);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        check(rejected, "negative distance must be rejected");
        std::cout << "delivery for 10 km: " << deliveryFee(10) << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
