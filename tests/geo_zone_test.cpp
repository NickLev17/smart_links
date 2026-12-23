#include <catch2/catch_test_macros.hpp>
#include <string>
#include <vector>                    
#include "../predicates/geo_zone.h"
#include "../core/context.h"

TEST_CASE("GeoZone: RU matches, BY not — страна из фикстуры, не резолвер")
{
    GeoZonePredicate p{std::vector<std::string>{"RU"}};   
    Context c; c.geo = "RU"; c.ip = "1.2.3.4"; c.ua = "x"; c.uri = "/";
    REQUIRE(p.test(c));
    c.geo = "BY";
    REQUIRE_FALSE(p.test(c));
}

TEST_CASE("GeoZone: пустой geo → false, не 'RU по умолчанию'")
{
    GeoZonePredicate p{std::vector<std::string>{"RU"}};   
    Context c; c.geo = ""; c.ip = "1.2.3.4";
    REQUIRE_FALSE(p.test(c));
}