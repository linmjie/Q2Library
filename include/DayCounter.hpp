#pragma once
#include <chrono>

/**
 * @brief A day counter object that starts a timer when default constructed
 *
 * @note could template to allow user to specify which clock they want to use
 */
class DayCounter {
public:
    /** @brief constructs the DayCounter object and starting the timer */
    DayCounter() noexcept;

    /**
     * @brief reads the current day based on the time since object construction
     *
     * @return an integer denoting the day
     */
    [[nodiscard]] int current_day() noexcept;

    static constexpr int SECONDS_PER_SIMULATED_DAY = 30;

private:
    // and they say Java has long type names
    std::chrono::system_clock::time_point start_time;
};
