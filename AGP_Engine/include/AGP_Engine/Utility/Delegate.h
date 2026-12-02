#pragma once

#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <ranges>
#include <utility>
#include <unordered_map>
#include <vector>

namespace AGPEngine {
using SubscriptionId = uint32_t;
constexpr SubscriptionId InvalidSubscription = UINT32_MAX;

    // TODO: Whole thing with unfortunately using raw ptrs, swap to weak + shared ptr for binding instances(owner)
template <typename... Params>
struct DelegateState {
    struct Slot {
        std::function<void(Params...)> func;
        // Flip switch for unbinding
        bool active{true};
    };

    std::unordered_map<SubscriptionId, std::shared_ptr<Slot>> slots{};
    mutable std::vector<std::shared_ptr<Slot>> slotSnapshot{};
    SubscriptionId next = 0;

    SubscriptionId add(std::function<void(Params...)> fn) {
        const SubscriptionId id = ++next;
        slots.insert({id, std::make_shared<Slot>(std::move(fn))});
        return id;
    }

    void remove(SubscriptionId id) {
        auto it = slots.find(id);
        if (it != slots.end()) {
            it->second->active = false;
            slots.erase(it);
        }

    }


};
    // Scoped bindings so delegates dont need to be manually unbound, on RAII principles
template <typename... Params>
class ScopedBinding {
    // Weak so unbind will fail if the delegate happened to be destroyed first
    std::weak_ptr<DelegateState<Params...>> m_state;
    SubscriptionId m_id {InvalidSubscription};

public:
    ScopedBinding() = default;
    ScopedBinding(std::weak_ptr<DelegateState<Params...>> state, SubscriptionId id):
        m_state(state), m_id(id){}

    ScopedBinding(const ScopedBinding& ) = delete;
    ScopedBinding& operator=(const ScopedBinding&) = delete;

    ScopedBinding(ScopedBinding&& sb) noexcept:
        m_state(std::move(sb.m_state)), m_id(std::exchange(sb.m_id, InvalidSubscription)){}
    ScopedBinding& operator=(ScopedBinding&& sb) noexcept {
        if (this != &sb) {
            unbind();
            m_state = std::move(sb.m_state);
            m_id = std::exchange(sb.m_id, InvalidSubscription);
        }

        return *this;
    }

    ~ScopedBinding() {unbind();}

    void unbind() {
        if (auto s = m_state.lock()) {
            s->remove(m_id);
        }
        m_state.reset();
        m_id = InvalidSubscription;
    }

    bool isBound() const {
        return m_id != InvalidSubscription && !m_state.expired();
    }
};

template <typename... Params>
class Delegate {
    using State = DelegateState<Params...>;

    std::shared_ptr<State> m_state = std::make_shared<State>();

public:
    Delegate() = default;
    Delegate(const Delegate&) = delete;
    Delegate& operator=(const Delegate&) = delete;

    // Bindings follow state so move should keep them valid
    Delegate(Delegate&& d) noexcept:
        m_state(std::exchange(d.m_state, std::make_shared<State>())){}

    Delegate& operator=(Delegate&& d) noexcept {
        if (this != &d) {
            m_state = std::exchange(d.m_state, std::make_shared<State>());
        }
        return *this;
    }

    SubscriptionId bindFunction(std::function<void(Params...)> fn) {
        if (!fn) {
           std::cerr << "AGP_ENGINE::DELEGATE: Cannot bind null function.\n";
           return InvalidSubscription;
        }

        return m_state->add(std::move(fn));
    }

    // Unscoped ver, needs unbinding before the owning object is dead
    template <class Owner>
    SubscriptionId bindFunction(Owner* owner, void (Owner::*func)(Params...)) {
        return bindFunction([owner, func](Params... p) {
            (owner->*func)(std::forward<Params>(p)...);
        });
    }

    ScopedBinding<Params...> bindScoped(std::function<void(Params...)> func) {
        return ScopedBinding<Params...>(m_state, bindFunction(std::move(func)));
    }


    template <class Owner>
    ScopedBinding<Params...> bindScoped(Owner* owner, void (Owner::*func)(Params...)) {
        return ScopedBinding<Params...>(m_state, bindFunction(owner, func));
    }

    void unbind(SubscriptionId id) { m_state->remove(id); }
    void clear() { m_state->slots.clear(); }
    size_t size() const { return m_state->slots.size(); }

    template <typename... Args>
    void broadcast(Args&&... args) const {
        m_state->slotSnapshot.clear();
        for (auto& slot: m_state->slots | std::ranges::views::values) {
            if (slot->active) {
                m_state->slotSnapshot.push_back(slot);
            }
        }

        for (auto& slot: m_state->slotSnapshot) {
            slot->func(std::forward<Args>(args)...);
        }
    }
};


    // Forward declaration to friend in state
    template<typename... Params>
    class SingleCastDelegate;

    template<typename... Params>
    class SingleScopedBinding;

    template<typename... Params>
    class SingleCastDelegateState {

        friend SingleCastDelegate<Params...>;
        friend SingleScopedBinding<Params...>;

        std::function<void(Params...)> m_func{};

        void set(std::function<void(Params...)> func) {
            m_func = func;
        }

        void remove() {m_func = nullptr;}
        bool isValid() const {return m_func != nullptr;}
    };

    template<typename... Params>
    class SingleScopedBinding {
        std::weak_ptr<SingleCastDelegateState<Params...>> m_state{};

    public:
        SingleScopedBinding() = default;
        SingleScopedBinding(std::weak_ptr<SingleCastDelegateState<Params...>> state): m_state(state){}

        SingleScopedBinding(const SingleScopedBinding&) = delete;
        SingleScopedBinding& operator=(const SingleScopedBinding&) = delete;

        SingleScopedBinding(SingleScopedBinding&& other) noexcept: m_state(std::move(other.m_state)) {}
        SingleScopedBinding& operator=(SingleScopedBinding&& sb) noexcept {
            if (this != &sb) {
                unbind();
                m_state = std::move(sb.m_state);
            }
            return *this;
        }


        void unbind() {
            if (auto s = m_state.lock()) {
                s->remove();
            }
        }

        ~SingleScopedBinding() {unbind();}

        bool isBound() const {
            return m_state.lock() != nullptr;
        }

    };

    template<typename... Params>
    class SingleCastDelegate {

        using State = SingleCastDelegateState<Params...>;
        std::shared_ptr<State> m_state{std::make_shared<State>()};

    public:
        template<typename... Args>
        void broadcast(Args&&... args) {
            m_state->m_func(std::forward<Args>(args)...);
        }

        void bind(std::function<void(Params...)> func) {
            m_state->set(std::move(func));
        }

        template <class Owner>
        void bind(Owner* owningObject, void (Owner::*func)(Params...)) {
            m_state->set([owningObject, func](Params... params) {
                (owningObject->*func)(std::forward<Params>(params)...);
            });
        }

        SingleScopedBinding<Params...> bindScoped(std::function<void(Params...)> func) {
            m_state->set(std::move(func));
            return SingleScopedBinding<Params...>(m_state);
        }

        template<class Owner>
        SingleScopedBinding<Params...> bindScoped(Owner* owningObject, void (Owner::*func)(Params...)) {
            bind(owningObject, func);
            return SingleScopedBinding<Params...>(m_state);
        }


        void unbind() {m_state->remove();}


    };

}
