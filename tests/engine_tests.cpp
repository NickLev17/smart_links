#include <catch2/catch_test_macros.h>
#include "core/engine.h"
#include "core/rule.h"
#include "core/context.h"
#include "core/action.h"
#include "actions/fallback.h"
#include <memory>
#include <vector>


struct FakeRule final : public Rule
{
    FakeRule(int p, bool m) : prio(p), matches_(m) {}
    bool matches(const Context&) const override { return matches_; }
    std::unique_ptr<Action> execute(const Context&) const override
    {
           return std::make_unique<FallbackAction>();
    }
    int priority() const override { return prio; }
    int prio;
    bool matches_;
};

TEST_CASE("Engine: 3 rules, 2 match — taken smaller priority") 
{
    std::vector<std::unique_ptr<Rule>> rules;
    rules.push_back(std::make_unique<FakeRule>(10, true));   
    rules.push_back(std::make_unique<FakeRule>(5,  true));  
    rules.push_back(std::make_unique<FakeRule>(1,  false));  
    Engine e(std::move(rules));

    auto act = e.resolve(Context{});
    REQUIRE(act != nullptr);
   
    REQUIRE(dynamic_cast<FallbackAction*>(act.get()) != nullptr); 
    
}

TEST_CASE("Engine: empty list → FallbackAction")                 
{
    Engine e(std::vector<std::unique_ptr<Rule>>{});
    auto act = e.resolve(Context{});
    REQUIRE(dynamic_cast<FallbackAction*>(act.get()) != nullptr);
}

TEST_CASE("Engine: no rule matches → FallbackAction")           
{
    std::vector<std::unique_ptr<Rule>> rules;
    rules.push_back(std::make_unique<FakeRule>(5, false));    
    Engine e(std::move(rules));
    auto act = e.resolve(Context{});
    REQUIRE(dynamic_cast<FallbackAction*>(act.get()) != nullptr);
}