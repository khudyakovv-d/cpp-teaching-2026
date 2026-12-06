#include "check.h"

#include <exception>
#include <functional>
#include <iostream>
#include <mutex>
#include <thread>

class TicketOffice {
public:
    bool tryBook() {
        std::lock_guard lock{mutex_};
        if (remaining_ == 0) {
            return false;
        }
        --remaining_;
        return true;
    }

private:
    std::mutex mutex_;
    int remaining_ = 1;
};

// Активный объект: при создании запускает собственный поток работы.
class Seller {
public:
    explicit Seller(TicketOffice& office)
        : worker_(&Seller::sell, this, std::ref(office)) {}

    ~Seller() {
        if (worker_.joinable()) {
            worker_.join();
        }
    }

    bool waitForResult() {
        if (worker_.joinable()) {
            worker_.join();
        }
        return booked_;
    }

private:
    static void sell(Seller* seller, TicketOffice& office) {
        seller->booked_ = office.tryBook();
    }

    bool booked_ = false; // Инициализируется до запуска worker_.
    std::thread worker_;
};

int main() {
    try {
        TicketOffice office;
        Seller first{office};
        Seller second{office};
        const bool firstResult = first.waitForResult();
        const bool secondResult = second.waitForResult();
        const int sold = static_cast<int>(firstResult) + static_cast<int>(secondResult);
        check(sold == 1, "only one seller may book the last ticket");
        check(!office.tryBook(), "no tickets must remain");
        std::cout << "tickets sold: " << sold << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
