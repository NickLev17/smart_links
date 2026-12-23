#include "../plugins/loader.h"
#include "../plugins/plugin_api.h"
#include <dlfcn.h>
#include <filesystem>
#include <stdexcept>
#include <vector>

PluginRegistry::PluginRegistry(const std::string& dir) : dir_(dir) {}
PluginRegistry::~PluginRegistry() = default; 

std::vector<std::unique_ptr<Rule>> PluginRegistry::load_all() {
    std::vector<std::unique_ptr<Rule>> out;
    for (const auto& e : std::filesystem::directory_iterator(dir_)) {
        if (e.path().extension() != ".so") continue;
        void* h = dlopen(e.path().c_str(), RTLD_NOW);
        if (!h) throw std::runtime_error("dlopen " + e.path().string() + ": " + dlerror());
        auto* c = reinterpret_cast<create_rule_fn>(dlsym(h, "create_rule"));
        auto* d = reinterpret_cast<destroy_rule_fn>(dlsym(h, "destroy_rule"));
        if (!c || !d) { dlclose(h); throw std::runtime_error("dlsym " + e.path().string()); }
        void* raw = c();
        out.push_back(std::unique_ptr<Rule>(reinterpret_cast<Rule*>(raw)));
    }
    return out;
}