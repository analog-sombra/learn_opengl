#include "ui/navigation/router.hpp"

#include <algorithm>

namespace ui::navigation
{
Router::Router(Route initial)
    : m_Stack{std::move(initial)}
{
}

const Route &Router::Current() const
{
    return m_Stack.back();
}

const std::vector<Route> &Router::History() const
{
    return m_Stack;
}

bool Router::CanGoBack() const
{
    return m_Stack.size() > 1;
}

bool Router::Navigate(const std::string &name, Params params)
{
    const Route from = Current();
    const Route to{name, std::move(params)};

    if (!CanTransition(from, to))
        return false;

    m_Stack.push_back(to);
    Notify(from, m_Stack.back());
    return true;
}

bool Router::Replace(const std::string &name, Params params)
{
    const Route from = Current();
    const Route to{name, std::move(params)};

    if (!CanTransition(from, to))
        return false;

    m_Stack.back() = to;
    Notify(from, m_Stack.back());
    return true;
}

bool Router::Back()
{
    if (!CanGoBack())
        return false;

    const Route from = Current();
    const Route to = m_Stack[m_Stack.size() - 2];

    if (!CanTransition(from, to))
        return false;

    m_Stack.pop_back();
    Notify(from, Current());
    return true;
}

void Router::Reset(const std::string &name, Params params)
{
    const Route from = Current();
    m_Stack.clear();
    m_Stack.push_back(Route{name, std::move(params)});
    Notify(from, Current());
}

void Router::AddGuard(Guard guard)
{
    m_Guards.push_back(std::move(guard));
}

Subscription Router::Subscribe(Listener listener, bool fireImmediately)
{
    const std::size_t id = m_NextListenerId++;
    m_Listeners.push_back(ListenerEntry{id, std::move(listener)});

    if (fireImmediately)
    {
        const Route &current = Current();
        m_Listeners.back().callback(current, current);
    }

    return Subscription([this, id]() { Unsubscribe(id); });
}

const std::string &Router::LastError() const
{
    return m_LastError;
}

bool Router::CanTransition(const Route &from, const Route &to)
{
    m_LastError.clear();

    for (const auto &guard : m_Guards)
    {
        std::string reason;
        if (!guard(from, to, reason))
        {
            m_LastError = reason;
            return false;
        }
    }

    return true;
}

void Router::Notify(const Route &from, const Route &to)
{
    for (const auto &listener : m_Listeners)
        listener.callback(from, to);
}

void Router::Unsubscribe(std::size_t id)
{
    m_Listeners.erase(
        std::remove_if(m_Listeners.begin(), m_Listeners.end(), [id](const ListenerEntry &entry) { return entry.id == id; }),
        m_Listeners.end());
}
} // namespace ui::navigation
