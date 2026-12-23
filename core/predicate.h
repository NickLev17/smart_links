#pragma once
#include "context.h"
class Predicate
{
    public:
    virtual bool test(const Context &) const = 0;
    virtual ~Predicate() = default;
};