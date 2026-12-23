#include "geo_zone.h"
GeoZonePredicate::GeoZonePredicate(std::unordered_set<std::string> codes) : m_isoCodes(std::move(codes))
{
}
bool GeoZonePredicate::test(const Context &ctx) const
{
    return !ctx.geo.empty() && m_isoCodes.find(ctx.geo) != m_isoCodes.end();
}