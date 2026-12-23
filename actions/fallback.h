#pragma once
#include "action.h"
class FallbackAction final : public Action
{
public: 
    HttpResponse run(const Context &) const override
    {
        return HttpResponse{302, "/default"};
    }
};