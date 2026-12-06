#include "check.h"

#include <exception>
#include <iostream>
#include <string_view>

class Instrument {
public:
    virtual ~Instrument() = default;
    virtual std::string_view play() const = 0;
};

class Violin : public Instrument {
public:
    std::string_view play() const override { return "violin sound"; }
};

class Membrane {
public:
    std::string_view strike() const { return "boom"; }
};

class Drum : public Instrument {
public:
    std::string_view play() const override { return membrane_.strike(); }

private:
    Membrane membrane_;
};

void perform(const Instrument& instrument) {
    std::cout << instrument.play() << '\n';
}

int main() {
    try {
        Violin violin;
        Drum drum;
        check(violin.play() == "violin sound", "violin must implement playing");
        check(drum.play() == "boom", "drum must use its membrane");
        perform(violin);
        perform(drum);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
