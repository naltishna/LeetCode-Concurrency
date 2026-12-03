#pragma once

#include <iostream>
#include <stdexcept>

#define custom_assert(expr) \
    do { \
        if (!(expr)) { \
            std::cerr << "Assertion failed: " << #expr << ", file " << __FILE__ << ", line " << __LINE__ << std::endl; \
            throw std::runtime_error("Assertion failed"); \
        } \
    } while (0) \
