#include <catch2/catch_test_macros.hpp>
#include "core/context.h"

#include "core/rule.h"
#include "core/action.h"
TEST_CASE("step1: fixture compiles and passes Context to nullptr-rule") {
    Context ctx{"/foo", std::chrono::system_clock::now(), "1.2.3.4", "RU", "curl/7.88", {}};
    Rule* r = nullptr;
    REQUIRE(r == nullptr);
    REQUIRE(ctx.geo == "RU");
}