#pragma once
#include <string>
#include "context.h"

struct HttpResponse {
    int status = 200;
    std::string location;
};

struct Action {
    virtual ~Action() = default;
    virtual HttpResponse run(const Context&) const = 0;
    virtual std::string location(const Context&) const = 0;
};