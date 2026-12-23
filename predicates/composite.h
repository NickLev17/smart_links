#pragma once
#include "core/predicate.h"
#include <memory>
#include <vector>

class AndPredicate final : public Predicate {
public:
    explicit AndPredicate(std::vector<std::unique_ptr<Predicate>> parts)
        : parts_(std::move(parts)) {}
 bool test(const Context& ctx) const override {
    if (parts_.empty()) return false;   
    for (const auto& p : parts_) if (!p->test(ctx)) return false;
    return true;
}
private:
    std::vector<std::unique_ptr<Predicate>> parts_;
};

class OrPredicate final : public Predicate {
public:
    explicit OrPredicate(std::vector<std::unique_ptr<Predicate>> parts)
        : parts_(std::move(parts)) {}
    bool test(const Context& ctx) const override {
        for (const auto& p : parts_) if (p->test(ctx)) return true;
        return false;
    }
private:
    std::vector<std::unique_ptr<Predicate>> parts_;
};

class NotPredicate final : public Predicate {
public:
    explicit NotPredicate(std::unique_ptr<Predicate> inner)
        : inner_(std::move(inner)) {}
    bool test(const Context& ctx) const override {
        return !inner_->test(ctx);
    }
private:
    std::unique_ptr<Predicate> inner_;
};