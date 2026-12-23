#include <catch2/catch_test_macros.hpp>
#include <memory>
#include <unordered_set>            // ← добавь
#include <vector>
#include "../predicates/geo_zone.h"
#include "../predicates/composite.h"
#include "../core/context.h"

TEST_CASE("Composite: (RU или BY) — Or; (RU и RU) — And; Not(BY) — не BY")
{
   
auto ru = std::make_unique<GeoZonePredicate>(std::vector<std::string>{"RU"});
auto by = std::make_unique<GeoZonePredicate>(std::vector<std::string>{"BY"});

    OrPredicate ruOrBy{std::vector<std::unique_ptr<Predicate>>{}};
 
    std::vector<std::unique_ptr<Predicate>> orParts;
    orParts.push_back(std::move(ru));
    orParts.push_back(std::move(by));
    OrPredicate ruOrBy2{std::move(orParts)};

  
  
    Context cRU; cRU.geo = "RU";
    auto ru2 = std::make_unique<GeoZonePredicate>(std::vector<std::string>{"RU"});
    auto by2 = std::make_unique<GeoZonePredicate>(std::vector<std::string>{"BY"});
    auto notBy = std::make_unique<NotPredicate>(std::move(by2));

    std::vector<std::unique_ptr<Predicate>> andParts;
    andParts.push_back(std::move(ru2));    // первая часть — RU, не by
    andParts.push_back(std::move(notBy));  // вторая — Not(BY)
    AndPredicate ruAndNotBy{std::move(andParts)};
    REQUIRE(ruAndNotBy.test(cRU));        // RU и (не BY) — true
   
}

TEST_CASE("Composite: пустой And → false (не 'всё матчится'), пустой Or → false")
{
    AndPredicate emptyAnd{std::vector<std::unique_ptr<Predicate>>{}};
    OrPredicate  emptyOr {std::vector<std::unique_ptr<Predicate>>{}};
    Context c; c.geo = "RU";
    REQUIRE_FALSE(emptyAnd.test(c));   // баг конфигурации не должен матчиться на всё
    REQUIRE_FALSE(emptyOr.test(c));
}