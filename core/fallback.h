#pragma once
#include "action.h"
class FallbackAction final : public Action
{
public: // Дефолтный URL. Не настраивается на шаге 2 — конфиг (ConfigLoader) это шаг 5.
    HttpResponse run(const Context &) const override
    {
        return HttpResponse{302, "/default"};
    }
    std::string location(const Context&) const override
    {return "/default";}
};