#pragma once

#include <string>

// Descriptor to describe certain behaviour or data on load
// Certain parameters such as name will not be changed unless the file is to be reloaded

namespace AGPEngine {

    struct ResourceLoadDescriptor {
        bool reloadIfExists{false};
        std::string name{};
    };

    // Using specialization to allow for other load descriptors
    template <typename T>
    struct LoadDescriptorFor {using type = ResourceLoadDescriptor;};

    template <typename T>
    using LoadDescriptorForT = LoadDescriptorFor<T>::type;


}
