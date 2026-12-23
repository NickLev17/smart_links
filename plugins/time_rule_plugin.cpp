#include "./plugin_api.h"
#include "plugins/predicate_rule.h"
#include "core/context.h"
#include "predicates/time_window.h"
#include <memory>
#include <vector>

extern "C" void* create_rule() {
    return new PredicateRule(
        std::make_unique<TimeWindowPredicate>(23 * 60, 0, std::vector<int>{}, 0));
}

extern "C" void destroy_rule(void* r) {
    delete static_cast<Rule*>(r);
}

extern "C" const char* rule_name() {
    return "time_rule";
}
