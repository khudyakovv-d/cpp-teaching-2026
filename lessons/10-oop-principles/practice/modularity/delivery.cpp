#include "delivery.h"

#include <stdexcept>

int deliveryFee(int distanceKm) {
    if (distanceKm < 0 || distanceKm > 1000) {
        throw std::invalid_argument("distance must be between 0 and 1000 km");
    }
    return 200 + 30 * distanceKm;
}
