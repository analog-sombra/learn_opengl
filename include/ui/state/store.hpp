#ifndef UILIB_UI_STATE_STORE_HPP
#define UILIB_UI_STATE_STORE_HPP

#include <any>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace ui::state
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

class Store
{
public:
    using Key = std::string;
    using AnyListener = std::function<void(const Key &key, const std::any &newValue, const std::any &oldValue)>;

    class Transaction
    {
    public:
        explicit Transaction(Store &store);
        Transaction(const Transaction &) = delete;
        Transaction &operator=(const Transaction &) = delete;
        Transaction(Transaction &&other) noexcept;
        Transaction &operator=(Transaction &&other) noexcept;
        ~Transaction();

        template <typename T>
        void Set(const Key &key, T value)
        {
            m_Pending[key] = std::any(std::move(value));
        }

        void Commit();

    private:
        Store *m_Store;
        bool m_Committed;
        std::unordered_map<Key, std::any> m_Pending;
    };

    template <typename T>
    void Set(const Key &key, T value)
    {
        SetAny(key, std::any(std::move(value)));
    }

    template <typename T>
    const T &Get(const Key &key) const
    {
        const auto it = m_Values.find(key);
        if (it == m_Values.end())
            throw std::runtime_error("state key not found: " + key);

        const T *typed = std::any_cast<T>(&it->second);
        if (typed == nullptr)
            throw std::runtime_error("state type mismatch for key: " + key);

        return *typed;
    }

    template <typename T>
    T GetOr(const Key &key, T fallback) const
    {
        const auto it = m_Values.find(key);
        if (it == m_Values.end())
            return fallback;

        const T *typed = std::any_cast<T>(&it->second);
        if (typed == nullptr)
            return fallback;

        return *typed;
    }

    template <typename T>
    Subscription Subscribe(const Key &key,
                           std::function<void(const T &newValue, const T &oldValue)> listener,
                           bool fireImmediately = false)
    {
        const std::size_t id = m_NextListenerId++;
        auto immediateListener = listener;

        m_Listeners[key].push_back(ListenerEntry{
            id,
            [listener = std::move(listener)](const std::any &newValue, const std::any &oldValue)
            {
                const T *newTyped = std::any_cast<T>(&newValue);
                if (newTyped == nullptr)
                    return;

                const T *oldTyped = std::any_cast<T>(&oldValue);
                if (oldTyped == nullptr)
                {
                    listener(*newTyped, *newTyped);
                    return;
                }

                listener(*newTyped, *oldTyped);
            }});

        if (fireImmediately)
        {
            const auto it = m_Values.find(key);
            if (it != m_Values.end())
            {
                const T *typed = std::any_cast<T>(&it->second);
                if (typed != nullptr)
                    immediateListener(*typed, *typed);
            }
        }

        return Subscription([this, key, id]() { Unsubscribe(key, id); });
    }

    bool Has(const Key &key) const;
    void Remove(const Key &key);
    void Clear();
    Transaction BeginTransaction();
    Subscription SubscribeAny(AnyListener listener, bool fireForExisting = false);

private:
    struct ListenerEntry
    {
        std::size_t id;
        std::function<void(const std::any &newValue, const std::any &oldValue)> callback;
    };

    struct AnyListenerEntry
    {
        std::size_t id;
        AnyListener callback;
    };

    void SetAny(const Key &key, std::any value);
    void Notify(const Key &key, const std::any &newValue, const std::any &oldValue);
    void Unsubscribe(const Key &key, std::size_t id);
    void UnsubscribeAny(std::size_t id);

    std::unordered_map<Key, std::any> m_Values;
    std::unordered_map<Key, std::vector<ListenerEntry>> m_Listeners;
    std::vector<AnyListenerEntry> m_AnyListeners;
    std::size_t m_NextListenerId = 1;
};
} // namespace ui::state

#endif // UILIB_UI_STATE_STORE_HPP
