#include "ui/components/component.hpp"

#include "ui/state/component_registry.hpp"

UIComponent::~UIComponent()
{
    if (!m_Key.empty())
        ui::state::ComponentRegistry::Instance().Unregister(m_Key, this);
}

void UIComponent::SetKey(const std::string &key)
{
    if (m_Key == key)
        return;

    if (!m_Key.empty())
        ui::state::ComponentRegistry::Instance().Unregister(m_Key, this);

    m_Key = key;

    if (!m_Key.empty())
        ui::state::ComponentRegistry::Instance().Register(m_Key, this);
}

const std::string &UIComponent::Key() const
{
    return m_Key;
}
