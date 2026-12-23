#pragma once
#include <string>
#include <vector>
#include <memory>
#include "../core/rule.h"

class PluginRegistry {
public:
    explicit PluginRegistry(const std::string& dir);
    ~PluginRegistry();

    std::vector<std::unique_ptr<Rule>> load_all();

    void reload_if_changed();

private:
    std::string dir_;
};