#ifndef UILIB_UI_STATE_COMPONENT_REGISTRY_HPP
#define UILIB_UI_STATE_COMPONENT_REGISTRY_HPP

#include <functional>
#include <string>
#include <unordered_map>

class UIComponent;

namespace ui::state
{
class ComponentRegistry
{
public:
    static ComponentRegistry &Instance();

    void Register(const std::string &key, UIComponent *component);
    void Unregister(const std::string &key, UIComponent *component);
    void Clear();

    UIComponent *Find(const std::string &key) const;

    template <typename T>
    T *As(const std::string &key) const
    {
        return dynamic_cast<T *>(Find(key));
    }

    void ForEach(const std::function<void(const std::string &, UIComponent *)> &visitor) const;

private:
    std::unordered_map<std::string, UIComponent *> m_Components;
};
} // namespace ui::state

#endif // UILIB_UI_STATE_COMPONENT_REGISTRY_HPP
