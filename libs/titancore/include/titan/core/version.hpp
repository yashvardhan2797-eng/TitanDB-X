#pragma once

#include <string>

namespace titan::core
{
    class Version final
    {
    public:
        static int major();
        static int minor();
        static int patch();

        static std::string string();
    };
}