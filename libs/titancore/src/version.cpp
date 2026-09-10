#include "titan/core/version.hpp"

namespace titan::core
{
    namespace
    {
        constexpr int MAJOR = 0;
        constexpr int MINOR = 1;
        constexpr int PATCH = 0;
    }

    int Version::major()
    {
        return MAJOR;
    }

    int Version::minor()
    {
        return MINOR;
    }

    int Version::patch()
    {
        return PATCH;
    }

    std::string Version::string()
    {
        return std::to_string(MAJOR) + "." +
               std::to_string(MINOR) + "." +
               std::to_string(PATCH);
    }
}