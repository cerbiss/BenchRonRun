#pragma once
#include <Windows.h>
#include <cstdint>

namespace bench {
    namespace present_hook {
        bool install();
        void shutdown();
    }
}
