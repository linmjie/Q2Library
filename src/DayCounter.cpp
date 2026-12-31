#include <DayCounter.hpp>
#include <chrono>

DayCounter::DayCounter() noexcept
    : start_time(std::chrono::system_clock::now()) {}

int DayCounter::current_day() noexcept {
    using namespace std::chrono;
    system_clock::time_point current_time = system_clock::now();
    seconds dt = duration_cast<seconds>(current_time - start_time);
    return dt.count() / DayCounter::SECONDS_PER_SIMULATED_DAY;
}
