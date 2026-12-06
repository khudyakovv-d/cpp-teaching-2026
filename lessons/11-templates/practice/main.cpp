#include "examples.h"

#include <iostream>
#include <string>
#include <tuple>
#include <vector>

namespace {

void runFunctions() {
    std::cout << "== function templates ==\n";
    std::cout << max_value(1, 2) << '\n';
    std::cout << max_value<double>(1, 2.5) << '\n';
    std::cout << max_value(std::string{"apple"}, std::string{"pear"}) << '\n';
    // max_value(1, 2.5); // T can't be both int and double.

    print(10);
    print(3.14);
}

void runClasses() {
    std::cout << "== class templates ==\n";
    Box<int> count{10};
    Box price{3.14}; // Box<double>
    count.set(20);
    std::cout << "boxes: " << count.get() << ", " << price.get() << '\n';

    StaticArray<int, 3> small;
    StaticArray<int, 5> large;
    small[0] = 7;
    std::cout << "static arrays: first = " << small[0] << ", sizes = "
              << small.size() << ", " << large.size() << '\n';

    Pair<int> point{1, 2}; // Pair<int, int>
    Pair<int, double> item{1, 2.5};
    std::cout << "pairs: " << point.second << ", " << item.second << '\n';
}

void runInstantiation() {
    std::cout << "== instantiation ==\n";
    std::vector<int> numbers{1, 2, 3};
    print_first(numbers);
    // print_first(10); // int has no indexing operation.

    Item<int> item{10};
    std::cout << "item: " << item.get() << '\n';
    // item.size(); // Instantiating this member tries to call size() on an int.
}

void runSpecialization() {
    std::cout << "== specialization ==\n";
    std::cout << TypeName<char>::get() << ", " << TypeName<int>::get() << ", "
              << TypeName<double>::get() << '\n';

    Wrapper<int>::print(10);
    std::vector<int> numbers{1, 2, 3};
    Wrapper<std::vector<int>>::print(numbers);

    static_assert(Factorial<5>::value == 120);
    std::cout << "factorial: " << Factorial<5>::value << '\n';
}

std::tuple<int, int> div_mod(int a, int b) {
    return {a / b, a % b};
}

void runVariadic() {
    std::cout << "== variadic templates ==\n";
    print_all("count: ", 3);
    static_assert(sum_all(1, 2, 3) == 6);
    std::cout << "sum: " << sum_all(1, 2, 3) << '\n';

    std::tuple<int, std::string, double> item{42, "hello", 3.14};
    std::cout << "tuple element: " << std::get<1>(item) << '\n';

    auto [quotient, remainder] = div_mod(10, 3);
    std::cout << "10 / 3: " << quotient << ", remainder = " << remainder << '\n';
    std::tie(std::ignore, remainder) = div_mod(11, 3);
    std::cout << "11 % 3: " << remainder << '\n';
}

} // namespace

int main() {
    runFunctions();
    runClasses();
    runInstantiation();
    runSpecialization();
    runVariadic();
}
