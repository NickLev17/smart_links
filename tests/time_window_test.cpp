#include <catch2/catch_test_macros.hpp>
#include <chrono>
#include "../predicates/time_window.h"
#include "../core/context.h"

using namespace std::chrono;

static Context ctxAt(minutes utcMinute)
{
    Context c;
    c.now = system_clock::time_point(utcMinute);   
    c.geo = "RU"; c.ip = "1.2.3.4"; c.ua = "x";
    return c;
}

TEST_CASE("TimeWindow: 23:59 inside, 00:00 next day outside — полуоткрытый [from,to)")
{
    
 TimeWindowPredicate p{1320, 1440, std::vector<int>{}, 0};   
    REQUIRE(p.test(ctxAt(minutes(1439))));   
    REQUIRE_FALSE(p.test(ctxAt(minutes(0))));
}

TEST_CASE("TimeWindow: переход через полночь [23:00, 01:00) — 23:59 и 00:00 внутри, 01:00 нет")
{
    TimeWindowPredicate p{1380, 60, std::vector<int>{}, 0};     
    REQUIRE(p.test(ctxAt(minutes(1439))));   
    REQUIRE(p.test(ctxAt(minutes(0))));      
    REQUIRE_FALSE(p.test(ctxAt(minutes(60)))); 
}

TEST_CASE("TimeWindow: tz-офсет двигает границу, UTC+3:30 на 23:59/00:00")
{
    
    TimeWindowPredicate p{1380, 1440, std::vector<int>{}, 210};
    
REQUIRE( p.test(ctxAt(minutes(1229))) );
REQUIRE_FALSE( p.test(ctxAt(minutes(1230))) );   
  
}



