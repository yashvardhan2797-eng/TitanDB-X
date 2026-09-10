#pragma once

#include <source_location>
#include <string>
#include <string_view>
#include <unordered_map>

#include "titan/core/error_types.hpp"

namespace titan::core
{
    class Error final
    {
    public:
        using Context = std::unordered_map<std::string, std::string>;

        Error(
            ErrorCode code,
            ErrorCategory category,
            ErrorSeverity severity,
            std::string message,
            std::source_location location = std::source_location::current()
        );

        [[nodiscard]] ErrorCode code() const noexcept;
        [[nodiscard]] ErrorCategory category() const noexcept;
        [[nodiscard]] ErrorSeverity severity() const noexcept;

        [[nodiscard]] std::string_view message() const noexcept;

        [[nodiscard]] std::string_view file() const noexcept;
        [[nodiscard]] std::string_view function() const noexcept;

        [[nodiscard]] std::uint_least32_t line() const noexcept;
        [[nodiscard]] std::uint_least32_t column() const noexcept;

        [[nodiscard]] const Context& context() const noexcept;

        void addContext(std::string key, std::string value);

        // Renders the diagnostic block from the error-system design doc,
        // e.g. code, category/severity, message, context and source location.
        [[nodiscard]] std::string toString() const;

    private:
        ErrorCode m_code;
        ErrorCategory m_category;
        ErrorSeverity m_severity;

        std::string m_message;

        std::string m_file;
        std::string m_function;

        std::uint_least32_t m_line;
        std::uint_least32_t m_column;

        Context m_context;
    };
}