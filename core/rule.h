#pragma once
#include "context.h"
#include "action.h"

struct Rule {
    virtual ~Rule() = default;
    virtual bool matches(const Context&) const = 0;
    virtual Action* execute(const Context&) const = 0;   
    virtual int priority() const = 0;
};