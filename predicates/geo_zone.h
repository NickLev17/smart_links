#pragma once
#include "core/predicate.h"
#include <string>
#include <vector>
#include <algorithm>

class GeoZonePredicate final : public Predicate {
public:
    explicit GeoZonePredicate(std::vector<std::string> codes, bool match_empty = false)
        : codes_(std::move(codes)), match_empty_(match_empty) {}

    bool test(const Context& ctx) const override {
        if (ctx.geo.empty()) return match_empty_;
        return std::find(codes_.begin(), codes_.end(), ctx.geo) != codes_.end();
    }

private:
    std::vector<std::string> codes_;
    bool match_empty_;
};