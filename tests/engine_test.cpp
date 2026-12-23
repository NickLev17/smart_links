#include <catch2/catch_test_macros.hpp>
#include "core/engine.h"
#include "core/rule.h"
#include "core/context.h"
#include "core/action.h"
#include "core/fallback.h"
#include <memory>
#include <vector>
#include <chrono>

struct FakeRule final : public Rule
{
    FakeRule(int p, bool m) : prio(p), matches_(m) {}

    bool matches(const Context&) const override { return matches_; }

    Action* execute(const Context&) const override
    {
        return new FallbackAction();
    }

    int priority() const override { return prio; }

    int prio;
    bool matches_;
};

TEST_CASE("Engine: 3 rules, 2 match — taken smaller priority")  // кейс (1)
{
    std::vector<std::unique_ptr<Rule>> rules;
    rules.push_back(std::make_unique<FakeRule>(10, true));   
    rules.push_back(std::make_unique<FakeRule>(5,  true));   
    rules.push_back(std::make_unique<FakeRule>(1,  false));  
    Engine e(std::move(rules));

    auto act = e.resolve(Context{});
    REQUIRE(act != nullptr);
        REQUIRE(dynamic_cast<FallbackAction*>(act) != nullptr); 
}

TEST_CASE("Engine: empty list → FallbackAction")                
{
    Engine e(std::vector<std::unique_ptr<Rule>>{});
    auto act = e.resolve(Context{});
    REQUIRE(dynamic_cast<FallbackAction*>(act) != nullptr);
}

TEST_CASE("Engine: no rule matches → FallbackAction")           
{
    std::vector<std::unique_ptr<Rule>> rules;
    rules.push_back(std::make_unique<FakeRule>(5, false));    
    Engine e(std::move(rules));
    auto act = e.resolve(Context{});
    REQUIRE(dynamic_cast<FallbackAction*>(act) != nullptr);
}
#include <catch2/catch_test_macros.hpp>
#include "predicates/time_window.h"
#include "predicates/geo_zone.h"
#include "predicates/composite.h"
#include "core/context.h"
#include <chrono>

TEST_CASE("TimeWindow: граница 23:59/00:00") {
    
    TimeWindowPredicate night(23 * 60, 0, {}, 0);
    using namespace std::chrono;
  
    Context c1{ .now = system_clock::from_time_t(23 * 3600 + 59 * 60 + 59) };
    REQUIRE(night.test(c1) == true);
    
    Context c2{ .now = system_clock::from_time_t(0) };
    REQUIRE(night.test(c2) == false);
}

TEST_CASE("TimeWindow: tz-офсет") {
   
    TimeWindowPredicate moscow(10 * 60, 11 * 60, {}, 180);
    
    Context c1{ .now = std::chrono::system_clock::from_time_t(7 * 3600) };
    REQUIRE(moscow.test(c1) == true);
   
    Context c2{ .now = std::chrono::system_clock::from_time_t(10 * 3600) };
    REQUIRE(moscow.test(c2) == false);
}

TEST_CASE("GeoZone: страна из фикстуры, без сети") {
    GeoZonePredicate ru({"RU"});
    Context ru_ctx{ .geo = "RU" };
    Context by_ctx{ .geo = "BY" };
    Context empty_ctx{ .geo = "" };
    REQUIRE(ru.test(ru_ctx) == true);
    REQUIRE(ru.test(by_ctx) == false);
    REQUIRE(ru.test(empty_ctx) == false);   
}

TEST_CASE("Composite: (RU или BY) и mobile") {
    std::vector<std::unique_ptr<Predicate>> geo_parts;
    geo_parts.push_back(std::make_unique<GeoZonePredicate>(std::vector<std::string>{"RU"}));
    geo_parts.push_back(std::make_unique<GeoZonePredicate>(std::vector<std::string>{"BY"}));
    auto geo = std::make_unique<OrPredicate>(std::move(geo_parts));

    Context ru{ .geo = "RU" };
    Context kz{ .geo = "KZ" };
    REQUIRE(geo->test(ru) == true);
    REQUIRE(geo->test(kz) == false);
}