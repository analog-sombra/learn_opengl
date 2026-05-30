#include "ui/state/store.hpp"

#include <algorithm>

namespace ui::state
{
Store::Transaction::Transaction(Store &store)
    : m_Store(&store),
      m_Committed(false)
{
}

Store::Transaction::Transaction(Transaction &&other) noexcept
    : m_Store(other.m_Store),
      m_Committed(other.m_Committed),
      m_Pending(std::move(other.m_Pending))
{
    other.m_Store = nullptr;
    other.m_Committed = true;
}

Store::Transaction &Store::Transaction::operator=(Transaction &&other) noexcept
{
    if (this == &other)
        return *this;

    if (!m_Committed)
        Commit();

    m_Store = other.m_Store;
    m_Committed = other.m_Committed;
    m_Pending = std::move(other.m_Pending);

    other.m_Store = nullptr;
    other.m_Committed = true;
    return *this;
}

Store::Transaction::~Transaction()
{
    if (!m_Committed)
        Commit();
}

void Store::Transaction::Commit()
{
    if (m_Committed || m_Store == nullptr)
        return;

    for (auto &[key, value] : m_Pending)
        m_Store->SetAny(key, std::move(value));

    m_Pending.clear();
    m_Committed = true;
}

bool Store::Has(const Key &key) const
{
    return m_Values.find(key) != m_Values.end();
}

void Store::Remove(const Key &key)
{
    m_Values.erase(key);
    m_Listeners.erase(key);
}

void Store::Clear()
{
    m_Values.clear();
    m_Listeners.clear();
    m_AnyListeners.clear();
}

Store::Transaction Store::BeginTransaction()
{
    return Transaction(*this);
}

Subscription Store::SubscribeAny(AnyListener listener, bool fireForExisting)
{
    const std::size_t id = m_NextListenerId++;
    m_AnyListeners.push_back(AnyListenerEntry{id, std::move(listener)});
    AnyListener &registered = m_AnyListeners.back().callback;

    if (fireForExisting)
    {
        for (const auto &[key, value] : m_Values)
            registered(key, value, value);
    }

    return Subscription([this, id]() { UnsubscribeAny(id); });
}

void Store::SetAny(const Key &key, std::any value)
{
    std::any oldValue;
    const auto it = m_Values.find(key);
    if (it != m_Values.end())
        oldValue = it->second;

    m_Values[key] = value;
    Notify(key, m_Values[key], oldValue);
}

void Store::Notify(const Key &key, const std::any &newValue, const std::any &oldValue)
{
    const auto it = m_Listeners.find(key);
    if (it != m_Listeners.end())
    {
        for (const ListenerEntry &entry : it->second)
            entry.callback(newValue, oldValue);
    }

    for (const AnyListenerEntry &entry : m_AnyListeners)
        entry.callback(key, newValue, oldValue);
}

void Store::Unsubscribe(const Key &key, std::size_t id)
{
    auto it = m_Listeners.find(key);
    if (it == m_Listeners.end())
        return;

    auto &listeners = it->second;
    listeners.erase(
        std::remove_if(listeners.begin(), listeners.end(), [id](const ListenerEntry &entry) { return entry.id == id; }),
        listeners.end());

    if (listeners.empty())
        m_Listeners.erase(it);
}

void Store::UnsubscribeAny(std::size_t id)
{
    m_AnyListeners.erase(
    std::remove_if(m_AnyListeners.begin(), m_AnyListeners.end(), [id](const AnyListenerEntry &entry) { return entry.id == id; }),
        m_AnyListeners.end());
}
} // namespace ui::state
