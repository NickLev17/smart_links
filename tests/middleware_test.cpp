#include <catch2/catch_test_macros.hpp>   
#include <memory>
#include <vector>
#include "../middleware/logger.h"
#include "core/context.h"
#include "core/engine.h"
#include "core/rule.h"
#include "core/action.h"
#include "core/fallback.h"

struct FakeRule final : public Rule {
    FakeRule(int p, bool m) : prio(p), matches_(m) {}
    bool matches(const Context&) const override { return matches_; }
    Action* execute(const Context&) const override { return new FallbackAction(); }
    int priority() const override { return prio; }
    int prio;
    bool matches_;
};

TEST_CASE("Logger: ровно 2 записи на запрос") {
    std::vector<std::unique_ptr<Rule>> rules;
    rules.push_back(std::make_unique<FakeRule>(5, true));
    Engine e(std::move(rules));
    RequestLoggerMiddleware mw(e);

    Context ctx{ .uri = "/a" };
    mw.handle(ctx);

    REQUIRE(mw.log().size() == 2);
    REQUIRE(mw.log()[0] == "in  /a");
    REQUIRE(mw.log()[1] == "out /a");
}