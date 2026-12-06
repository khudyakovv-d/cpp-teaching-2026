#include <cstddef>
#include <iostream>

namespace {

template <typename T, std::size_t N>
constexpr std::size_t array_size(const T (&)[N]) {
    return N;
}

template <typename T, std::size_t N>
struct ArraySum {
    static constexpr T sum(const T* data) {
        return ArraySum<T, N - 1>::sum(data) + data[N - 1];
    }
};

template <typename T>
struct ArraySum<T, 1> {
    static constexpr T sum(const T* data) {
        return data[0];
    }
};

template <typename T, std::size_t N>
constexpr T sum_array(const T (&data)[N]) {
    return ArraySum<T, N>::sum(data);
}

} // namespace

int main() {
    constexpr int data[]{1, 2, 3};
    constexpr double single[]{2.5};
    static_assert(array_size(data) == 3);
    static_assert(sum_array(data) == 6);
    static_assert(sum_array(single) == 2.5);
    std::cout << "array size: " << array_size(data) << '\n';
    std::cout << "array sum: " << sum_array(data) << '\n';
}
