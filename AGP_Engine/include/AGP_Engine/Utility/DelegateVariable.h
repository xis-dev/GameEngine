#pragma once

#include "Delegate.h"

namespace AGPEngine {

    // Variable that fires an event on change
    template<typename T>
    struct DelegateVariable {
        T value;
        Delegate<const T&> delegate{};

        void changeValue(const T& val) {
            value = val;
            delegate.broadcast(value);
        }
    };
}