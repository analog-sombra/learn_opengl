#ifndef UILIB_UI_NAVIGATION_PAGES_HPP
#define UILIB_UI_NAVIGATION_PAGES_HPP

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

#include "ui/components/component.hpp"
#include "ui/navigation/router.hpp"
#include "ui/state/component_registry.hpp"
#include "ui/state/store.hpp"

namespace ui::navigation
{
struct AppContext
{
    std::shared_ptr<ui::state::Store> state;
    std::shared_ptr<Router> router;
    ui::state::ComponentRegistry *registry = nullptr;
};

class PageRegistry
{
public:
    using PageFactory = std::function<std::unique_ptr<UIComponent>(AppContext &ctx)>;

    void Register(const std::string &routeName, PageFactory factory);
    bool Has(const std::string &routeName) const;

    std::unique_ptr<UIComponent> BuildCurrent(AppContext &ctx) const;
    std::unique_ptr<UIComponent> Build(const std::string &routeName, AppContext &ctx) const;

private:
    std::unordered_map<std::string, PageFactory> m_Factories;
};
} // namespace ui::navigation

#endif // UILIB_UI_NAVIGATION_PAGES_HPP
