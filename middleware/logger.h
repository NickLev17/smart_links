#pragma once
#include "../core/engine.h"
#include "../core/context.h"
#include <string>
#include <vector>

class RequestLoggerMiddleware {
public:
    explicit RequestLoggerMiddleware(Engine& engine) : engine_(engine) {}

    Action* handle(const Context& ctx) {
        log_.push_back("in  " + ctx.uri);          
        Action* act = engine_.resolve(ctx);         
        log_.push_back("out " + ctx.uri);          
        return act;
    }

    const std::vector<std::string>& log() const { return log_; }

private:
    Engine& engine_;
    std::vector<std::string> log_;
};