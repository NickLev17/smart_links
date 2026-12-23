#include "engine.h"
#include "fallback.h"   
#include <algorithm>

Engine::Engine(std::vector<std::unique_ptr<Rule>> rules)
    : m_rules(std::move(rules)) {
    std::sort(m_rules.begin(), m_rules.end(),
              [](const auto& a, const auto& b){ return a->priority() < b->priority(); });
}

Action* Engine::resolve(const Context& ctx) const {
    for (auto& rule : m_rules) {
        if (rule->matches(ctx)) {
            return rule->execute(ctx);
        }
    }
    return new FallbackAction();   
}