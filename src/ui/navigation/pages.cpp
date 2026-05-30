#include "ui/navigation/pages.hpp"

#include <stdexcept>

void ui::navigation::PageRegistry::Register(const std::string &routeName, PageFactory factory)
{
    m_Factories[routeName] = std::move(factory);
}

bool ui::navigation::PageRegistry::Has(const std::string &routeName) const
{
    return m_Factories.find(routeName) != m_Factories.end();
}

std::unique_ptr<UIComponent> ui::navigation::PageRegistry::BuildCurrent(AppContext &ctx) const
{
    return Build(ctx.router->Current().name, ctx);
}

std::unique_ptr<UIComponent> ui::navigation::PageRegistry::Build(const std::string &routeName, AppContext &ctx) const
{
    const auto it = m_Factories.find(routeName);
    if (it == m_Factories.end())
        throw std::runtime_error("No page factory registered for route: " + routeName);

    return it->second(ctx);
}
