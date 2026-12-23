#pragma once
#include <memory>
#include <vector>
#include "rule.h"
#include "action.h"

class Engine {
public:
    explicit Engine(std::vector<std::unique_ptr<Rule>> rules);
    Action* resolve(const Context& ctx) const;   
private:
    std::vector<std::unique_ptr<Rule>> m_rules;
};