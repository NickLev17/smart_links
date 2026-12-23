#include "httplib.h"
#include "core/engine.h"
#include "core/context.h"
#include "core/rule.h"
#include "core/action.h"
#include "core/fallback.h"
#include "predicates/time_window.h"
#include "plugins/predicate_rule.h"
#include <memory>
#include <vector>
#include <chrono>

int main() {
    std::vector<std::unique_ptr<Rule>> rules;
    rules.push_back(std::make_unique<PredicateRule>(
        std::make_unique<TimeWindowPredicate>(23 * 60, 0, std::vector<int>{}, 0)));

    Engine e(std::move(rules));
    httplib::Server svr;

    svr.Get("/resolve", [&](const httplib::Request&, httplib::Response& res) {
        Context ctx{ .uri = "/resolve", .now = std::chrono::system_clock::now() };
        Action* act = e.resolve(ctx);
        HttpResponse r = act->run(ctx);
        res.status = r.status;
        res.set_header("Location", r.location);
    });

    svr.listen("0.0.0.0", 8080);
}
