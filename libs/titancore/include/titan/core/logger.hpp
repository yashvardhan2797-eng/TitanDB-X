#pragma once

#include <chrono>
#include <iostream>
#include <mutex>
#include <string_view>

#include "titan/core/error.hpp"
#include "titan/core/error_types.hpp"

namespace titan::core
{
    // Minimal thread-safe console logger.
    // Console output only; file sinks and levels filtering
    // belong to the future TitanCore diagnostic subsystem.
    class Logger final
    {
    public:
        static void log(ErrorSeverity severity, std::string_view message);
        static void log(const Error& error);

        static void info(std::string_view message);
        static void warning(std::string_view message);
        static void error(std::string_view message);
        static void critical(std::string_view message);
        static void fatal(std::string_view message);

        static void setStream(ErrorSeverity severity, std::ostream& stream);

    private:
        static std::mutex& mutex();
        static std::ostream*& streamFor(ErrorSeverity severity);
        static std::string timestamp();
    };
}
