#include <catch2/catch_test_macros.hpp>
#include <memory>
#include <vector>
#include <string>
#include <chrono>
#include "core/container.h"
#include "core/rule.h"
#include "core/context.h"
#include "core/engine.h"
#include "core/fallback.h"
#include "predicates/time_window.h"

struct PredicateRule final : public Rule {
    std::unique_ptr<Predicate> pred;
    explicit PredicateRule(std::unique_ptr<Predicate> p) : pred(std::move(p)) {}
    bool matches(const Context& ctx) const override { return pred->test(ctx); }
    Action* execute(const Context&) const override { return new FallbackAction(); }
    int priority() const override { return 5; }
};

TEST_CASE("Container: Rule и TimeWindowPredicate без new в клиенте")
{
    Container c;
    c.register_type("time_rule", [] {
        return static_cast<Rule*>(new PredicateRule(
            std::make_unique<TimeWindowPredicate>(23 * 60, 0, std::vector<int>{}, 0)));
    });

    auto r = c.resolve<Rule>("time_rule");
    REQUIRE(r != nullptr);

    Context late; late.now = std::chrono::system_clock::from_time_t(23 * 3600 + 59 * 60 + 59);
    Context midnight; midnight.now = std::chrono::system_clock::from_time_t(0);
    REQUIRE(r->matches(late) == true);
    REQUIRE(r->matches(midnight) == false);
}