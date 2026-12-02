#pragma once

#include <chrono>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <string>
#include <vector>
#include <ios>

#include <iomanip> // for std::setprecision

#define custom_assert(expr) \
    do { \
        if (!(expr)) { \
            std::cerr << "Assertion failed: " << #expr << ", file " << __FILE__ << ", line " << __LINE__ << std::endl; \
            /* it is possible to throw an exception instead of abort */ \
            throw std::runtime_error("Assertion failed"); \
        } \
    } while (0) \

std::chrono::high_resolution_clock::time_point get_current_time();
void print_elapsed_time(
    std::chrono::high_resolution_clock::time_point start_time,
    std::chrono::high_resolution_clock::time_point end_time,
    const std::string& mesg);

/**
 * Vector of vectors to string.
 *
 * For example output: "{ {1, 2}, {1, 4}, {1, 6} }"
 */
template <typename T>
std::string vectors_to_string(std::vector<std::vector<T>> vecs) {
    if (vecs.empty()) {
        return "{ }";
    }

    std::ostringstream ss;
    ss << "{ ";

    for (int i = 0; i < vecs.size(); ++i) {
        ss << "{";
        for (int j = 0; j < vecs[i].size(); ++j) {
            ss << vecs[i][j];
            if (j < vecs[i].size() - 1) {
                ss << ", ";
            }
        }
        ss << "}";

        if (i < vecs.size() - 1) {
            ss << ", ";
        }
    }

    ss << " }";

    return ss.str();
}

/**
 * Vector of T to string.
 *
 * For example output: "{ 1, 2, 4 }" or "{ 8.0, 6.0, 8.0, 8.0, 5.0 }"
 */
template <typename T>
std::string vector_to_string(const std::vector<T>& vec) {
    if (vec.empty()) {
        return "{ }";
    }

    std::ostringstream ss;
    ss << "{ ";

    for (int i = 0; i < vec.size(); ++i) {
        if constexpr (std::is_arithmetic_v<T>) {  // (c++11) if constexpr (std::is_arithmetic<T>::value) {
            ss << std::fixed << std::setprecision(1) << vec[i];
        }
        else if constexpr (std::is_convertible_v<T, std::string>) {
            ss << static_cast<std::string>(vec[i]);
        }
        else {
            ss << "[unsupported type]";
        }

        if (i < vec.size() - 1) {
            ss << ", ";
        }
    }

    ss << " }";

    return ss.str();
}
