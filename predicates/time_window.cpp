#include "time_window.h" 
using namespace std::chrono;
 TimeWindowPredicate::TimeWindowPredicate(minutes from, minutes to, int tzOffset) : m_from(from), m_to(to), m_tzOffset(tzOffset) 
 {

 } 
 bool TimeWindowPredicate::test(const Context& ctx) const 
 { 
    const auto utcMin = duration_cast<minutes>(ctx.now.time_since_epoch()).count() % 1440;
     const auto local = static_cast<int>((utcMin + m_tzOffset + 1440) % 1440); 
     if (m_from < m_to) return local >= m_from.count() && local < m_to.count();
     return local >= m_from.count() || local < m_to.count(); 
    }