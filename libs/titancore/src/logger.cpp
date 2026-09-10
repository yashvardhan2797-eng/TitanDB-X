#include "titan/core/logger.hpp"

#include <ctime>
#include <iomanip>
#include <sstream>

#include "titan/core/error_format.hpp"

namespace titan::core
{
    void Logger::log(ErrorSeverity severity, std::string_view message)
    {
        std::lock_guard<std::mutex> guard(mutex());

        *streamFor(severity) << '[' << timestamp() << "] ["
                             << toString(severity) << "] "
                             << message << '\n';
    }

    void Logger::log(const Error& error)
    {
        log(error.severity(), error.toString());
    }

    void Logger::info(std::string_view message)
    {
        log(ErrorSeverity::Info, message);
    }

    void Logger::warning(std::string_view message)
    {
        log(ErrorSeverity::Warning, message);
    }

    void Logger::error(std::string_view message)
    {
        log(ErrorSeverity::Error, message);
    }

    void Logger::critical(std::string_view message)
    {
        log(ErrorSeverity::Critical, message);
    }

    void Logger::fatal(std::string_view message)
    {
        log(ErrorSeverity::Fatal, message);
    }

    void Logger::setStream(ErrorSeverity severity, std::ostream& stream)
    {
        std::lock_guard<std::mutex> guard(mutex());
        streamFor(severity) = &stream;
    }

    std::mutex& Logger::mutex()
    {
        static std::mutex instance;
        return instance;
    }

    std::ostream*& Logger::streamFor(ErrorSeverity severity)
    {
        // Info/Warning go to stdout; problems go to stderr.
        static std::ostream* infoStream = &std::cout;
        static std::ostream* warningStream = &std::cout;
        static std::ostream* errorStream = &std::cerr;
        static std::ostream* criticalStream = &std::cerr;
        static std::ostream* fatalStream = &std::cerr;

        switch (severity)
        {
            case ErrorSeverity::Info:
                return infoStream;
            case ErrorSeverity::Warning:
                return warningStream;
            case ErrorSeverity::Error:
                return errorStream;
            case ErrorSeverity::Critical:
                return criticalStream;
            case ErrorSeverity::Fatal:
                return fatalStream;
        }

        return errorStream;
    }

    std::string Logger::timestamp()
    {
        const auto now = std::chrono::system_clock::now();
        const std::time_t time = std::chrono::system_clock::to_time_t(now);

        std::tm brokenDown{};
#if defined(_WIN32)
        localtime_s(&brokenDown, &time);
#else
        localtime_r(&time, &brokenDown);
#endif

        std::ostringstream stream;
        stream << std::put_time(&brokenDown, "%Y-%m-%d %H:%M:%S");
        return stream.str();
    }
}
