#ifndef UILIB_UI_NAVIGATION_ROUTER_HPP
#define UILIB_UI_NAVIGATION_ROUTER_HPP

#include <cstddef>
#include <functional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace ui::navigation
{
class Subscription
{
public:
    Subscription() = default;
    explicit Subscription(std::function<void()> cancel)
        : m_Cancel(std::move(cancel))
    {
    }

    Subscription(const Subscription &) = delete;
    Subscription &operator=(const Subscription &) = delete;

    Subscription(Subscription &&other) noexcept
        : m_Cancel(std::move(other.m_Cancel))
    {
        other.m_Cancel = nullptr;
    }

    Subscription &operator=(Subscription &&other) noexcept
    {
        if (this == &other)
            return *this;
        Unsubscribe();
        m_Cancel = std::move(other.m_Cancel);
        other.m_Cancel = nullptr;
        return *this;
    }

    ~Subscription()
    {
        Unsubscribe();
    }

    void Unsubscribe()
    {
        if (m_Cancel)
        {
            m_Cancel();
            m_Cancel = nullptr;
        }
    }

private:
    std::function<void()> m_Cancel;
};

struct Route
{
    std::string name;
    std::unordered_map<std::string, std::string> params;
};

class Router
{
public:
    using Params = std::unordered_map<std::string, std::string>;
    using Listener = std::function<void(const Route &from, const Route &to)>;
    using Guard = std::function<bool(const Route &from, const Route &to, std::string &reason)>;

    explicit Router(Route initial = Route{"home", {}});

    const Route &Current() const;
    const std::vector<Route> &History() const;

    bool CanGoBack() const;
    bool Navigate(const std::string &name, Params params = {});
    bool Replace(const std::string &name, Params params = {});
    bool Back();
    void Reset(const std::string &name, Params params = {});

    void AddGuard(Guard guard);
    Subscription Subscribe(Listener listener, bool fireImmediately = false);

    const std::string &LastError() const;

private:
    struct ListenerEntry
    {
        std::size_t id;
        Listener callback;
    };

    bool CanTransition(const Route &from, const Route &to);
    void Notify(const Route &from, const Route &to);
    void Unsubscribe(std::size_t id);

    std::vector<Route> m_Stack;
    std::vector<Guard> m_Guards;
    std::vector<ListenerEntry> m_Listeners;
    std::size_t m_NextListenerId = 1;
    std::string m_LastError;
};
} // namespace ui::navigation

#endif // UILIB_UI_NAVIGATION_ROUTER_HPP
