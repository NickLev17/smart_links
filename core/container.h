#pragma once
#include <any>
#include <memory>
#include <string>
#include <unordered_map>
#include <functional>

class Container {
public:
    using Factory = std::function<std::any()>;

    void register_type(const std::string& key, Factory f) {
        factories_[key] = std::move(f);
    }

    template <typename T>
    std::unique_ptr<T> resolve(const std::string& key) {
        auto it = factories_.find(key);
        if (it == factories_.end())
            throw std::runtime_error("Container: unknown key '" + key + "'");
        return std::unique_ptr<T>(std::any_cast<T*>(it->second()));
    }

private:
    std::unordered_map<std::string, Factory> factories_;
};