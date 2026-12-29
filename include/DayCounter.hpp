#pragma once
#include <chrono>

/**
 * @note could template to allow user to specify which clock they want to use
 */
class DayCounter {
public:
    DayCounter() noexcept;

    [[nodiscard]] int current_day() noexcept;

private:
    // and they say Java has long type names
    std::chrono::system_clock::time_point start_time;
};
