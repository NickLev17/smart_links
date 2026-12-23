#include "composite.h"
AndPredicate::AndPredicate(std::vector<std::unique_ptr<Predicate>> parts) : m_parts(std::move(parts))
{
}
OrPredicate::OrPredicate(std::vector<std::unique_ptr<Predicate>> parts) : m_parts(std::move(parts))
{
}
NotPredicate::NotPredicate(std::unique_ptr<Predicate> inner) : m_inner(std::move(inner))
{
}
bool AndPredicate::test(const Context &ctx) const
{
    for (const auto &p : m_parts)
        if (!p->test(ctx))
            return false; // первое НЕ-сработавшее — false, short-circuit
    return m_parts.empty() == false;
}
bool OrPredicate::test(const Context &ctx) const
{
    for (const auto &p : m_parts)
        if (p->test(ctx))
            return true;
    return false;
}
bool NotPredicate::test(const Context &ctx) const
{
    return !m_inner->test(ctx);
}