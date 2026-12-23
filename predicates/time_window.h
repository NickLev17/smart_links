#pragma once
#include "core/predicate.h"
#include <chrono>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
class TimeWindowPredicate final : public Predicate {
public:
    
    TimeWindowPredicate(int from_min, int to_min,
                        std::vector<int> days,
                        int tz_offset_min = 0)
        : from_min_(from_min), to_min_(to_min),
          days_(std::move(days)), tz_offset_min_(tz_offset_min) {}

    bool test(const Context& ctx) const override {
        using namespace std::chrono;
        auto tp = system_clock::to_time_t(ctx.now) + tz_offset_min_ * 60;
        std::tm local{};
        gmtime_r(reinterpret_cast<time_t*>(&tp), &local);   
        int minutes = local.tm_hour * 60 + local.tm_min;

        int dow = (local.tm_wday == 0) ? 7 : local.tm_wday;
        if (!days_.empty() && std::find(days_.begin(), days_.end(), dow) == days_.end())
            return false;

        if (from_min_ <= to_min_)
            return minutes >= from_min_ && minutes < to_min_;   
        return minutes >= from_min_ || minutes < to_min_;
    }

private:
    int from_min_;
    int to_min_;
    std::vector<int> days_;
    int tz_offset_min_;
};