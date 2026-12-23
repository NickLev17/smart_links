#include <catch2/catch_test_macros.hpp>
#include "plugins/loader.h"
#include "core/context.h"
#include "core/rule.h"
#include <chrono>
#include <filesystem>
#include <string>
#include <vector>

TEST_CASE("PluginRegistry: правило из .so матчится на фикстуре 23:59:59", "[plugin]")
{
    PluginRegistry reg("/home/ubuntu/Desktop/smart-links/build");
    auto rules = reg.load_all();

    REQUIRE(rules.size() >= 1);

    Context ctx{ .now = std::chrono::system_clock::from_time_t(23 * 3600 + 59 * 60 + 59) };
    REQUIRE(rules[0]->matches(ctx) == true);
}

TEST_CASE("PluginRegistry: правило появилось без рестарта процесса", "[plugin]")
{
    std::string dir = "/home/ubuntu/Desktop/smart-links/build";

    REQUIRE(std::filesystem::copy_file("/home/ubuntu/Desktop/smart-links/build/libtime_rule.so",
                                     dir + "/libtime_rule_copy.so",
                                     std::filesystem::copy_options::overwrite_existing));

    PluginRegistry reg(dir);
    REQUIRE(reg.load_all().size() >= 2);
}