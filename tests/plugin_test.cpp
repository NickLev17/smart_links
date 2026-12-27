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
    std::filesystem::path build_dir = BUILD_DIR;
    PluginRegistry reg(build_dir.string());
    auto rules = reg.load_all();

    REQUIRE(rules.size() >= 1);

    Context ctx{ .now = std::chrono::system_clock::from_time_t(23 * 3600 + 59 * 60 + 59) };
    REQUIRE(rules[0]->matches(ctx) == true);
}

TEST_CASE("PluginRegistry: правило появилось без рестарта процесса", "[plugin]")
{
    std::filesystem::path build_dir = BUILD_DIR;
    std::string dir = build_dir.string();

    std::filesystem::path so_src = build_dir / "libtime_rule.so";
    REQUIRE(std::filesystem::exists(so_src));

    REQUIRE(std::filesystem::copy_file(so_src, build_dir / "libtime_rule_copy.so",
                                       std::filesystem::copy_options::overwrite_existing));

    PluginRegistry reg(dir);
    REQUIRE(reg.load_all().size() >= 2);
}
