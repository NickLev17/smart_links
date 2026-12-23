#pragma once
#include "core/rule.h"
#include "core/predicate.h"
#include "core/action.h"
#include "core/fallback.h"
#include <memory>

struct PredicateRule final : public Rule {
    std::unique_ptr<Predicate> pred;

    explicit PredicateRule(std::unique_ptr<Predicate> p)
        : pred(std::move(p)) {}

    bool matches(const Context& ctx) const override { return pred->test(ctx); }
    Action* execute(const Context&) const override { return new FallbackAction(); }
    int priority() const override { return 5; }
};