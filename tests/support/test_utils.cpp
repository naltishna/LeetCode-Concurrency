#include <chrono>
#include <string>

#include "test_utils.h"

std::chrono::high_resolution_clock::time_point get_current_time() {
    return std::chrono::high_resolution_clock::now();
}

void print_elapsed_time(
    std::chrono::high_resolution_clock::time_point start_time,
    std::chrono::high_resolution_clock::time_point end_time,
    const std::string& mesg) {
#if PRINT_ENABLED
    std::cout << mesg << "=" << (end_time - start_time).count() << " sec." << std::endl;
#endif
}
