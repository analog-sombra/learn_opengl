#include "ui/state/component_registry.hpp"

#include "ui/components/component.hpp"

namespace ui::state
{
ComponentRegistry &ComponentRegistry::Instance()
{
    static ComponentRegistry instance;
    return instance;
}

void ComponentRegistry::Register(const std::string &key, UIComponent *component)
{
    if (key.empty() || component == nullptr)
        return;

    m_Components[key] = component;
}

void ComponentRegistry::Unregister(const std::string &key, UIComponent *component)
{
    if (key.empty() || component == nullptr)
        return;

    const auto it = m_Components.find(key);
    if (it == m_Components.end())
        return;

    if (it->second == component)
        m_Components.erase(it);
}

void ComponentRegistry::Clear()
{
    m_Components.clear();
}

UIComponent *ComponentRegistry::Find(const std::string &key) const
{
    const auto it = m_Components.find(key);
    if (it == m_Components.end())
        return nullptr;
    return it->second;
}

void ComponentRegistry::ForEach(const std::function<void(const std::string &, UIComponent *)> &visitor) const
{
    for (const auto &[key, component] : m_Components)
        visitor(key, component);
}
} // namespace ui::state
