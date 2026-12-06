#pragma once

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
T max_value(T a, T b) {
    return a < b ? b : a;
}

inline void print(int value) {
    std::cout << "int: " << value << '\n';
}

template <typename T>
void print(const T& value) {
    std::cout << "T: " << value << '\n';
}

template <typename T>
class Box {
public:
    explicit Box(const T& value) : value_(value) {}

    const T& get() const;
    void set(const T& value) { value_ = value; }

private:
    T value_;
};

template <typename T>
const T& Box<T>::get() const {
    return value_;
}

template <typename T, std::size_t N>
class StaticArray {
    static_assert(N > 0, "StaticArray requires a positive size");

public:
    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }
    constexpr std::size_t size() const { return N; }

private:
    T data_[N]{};
};

template <typename T, typename U = T>
struct Pair {
    T first;
    U second;
};

template <typename T>
void print_first(const T& container) {
    std::cout << container[0] << '\n';
}

template <typename T>
struct Item {
    T value;
    const T& get() const { return value; }
    auto size() const { return value.size(); }
};

template <typename T>
struct TypeName {
    static std::string get() { return "unknown"; }
};

template <>
struct TypeName<int> {
    static std::string get() { return "int"; }
};

template <>
struct TypeName<double> {
    static std::string get() { return "double"; }
};

template <typename T>
struct Wrapper {
    static void print(const T& value) {
        std::cout << "value: " << value << '\n';
    }
};

template <typename T>
struct Wrapper<std::vector<T>> {
    static void print(const std::vector<T>& values) {
        std::cout << "vector, size = " << values.size() << '\n';
    }
};

template <unsigned N>
struct Factorial {
    static constexpr unsigned value = N * Factorial<N - 1>::value;
};

template <>
struct Factorial<0> {
    static constexpr unsigned value = 1;
};

template <typename... Ts>
void print_all(Ts... args) {
    (std::cout << ... << args) << '\n';
}

template <typename... Ts>
constexpr auto sum_all(Ts... args) {
    return (... + args);
}
