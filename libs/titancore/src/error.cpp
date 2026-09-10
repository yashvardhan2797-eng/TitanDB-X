#include "titan/core/error.hpp"

#include <sstream>
#include <utility>

#include "titan/core/error_format.hpp"

namespace titan::core
{
    Error::Error(
        ErrorCode code,
        ErrorCategory category,
        ErrorSeverity severity,
        std::string message,
        std::source_location location
    )
        : m_code(code),
          m_category(category),
          m_severity(severity),
          m_message(std::move(message)),
          m_file(location.file_name()),
          m_function(location.function_name()),
          m_line(location.line()),
          m_column(location.column())
    {
    }

    ErrorCode Error::code() const noexcept
    {
        return m_code;
    }

    ErrorCategory Error::category() const noexcept
    {
        return m_category;
    }

    ErrorSeverity Error::severity() const noexcept
    {
        return m_severity;
    }

    std::string_view Error::message() const noexcept
    {
        return m_message;
    }

    std::string_view Error::file() const noexcept
    {
        return m_file;
    }

    std::string_view Error::function() const noexcept
    {
        return m_function;
    }

    std::uint_least32_t Error::line() const noexcept
    {
        return m_line;
    }

    std::uint_least32_t Error::column() const noexcept
    {
        return m_column;
    }

    const Error::Context& Error::context() const noexcept
    {
        return m_context;
    }

    void Error::addContext(std::string key, std::string value)
    {
        m_context.insert_or_assign(
            std::move(key),
            std::move(value)
        );
    }

    std::string Error::toString() const
    {
        std::ostringstream stream;

        stream << displayCode(m_code) << '\n'
               << ::titan::core::toString(m_category) << " / "
               << ::titan::core::toString(m_severity) << "\n\n"
               << m_message << "\n\n";

        for (const auto& [key, value] : m_context)
        {
            stream << key << " : " << value << '\n';
        }

        if (!m_context.empty())
        {
            stream << '\n';
        }

        stream << "File     : " << m_file << '\n'
               << "Function : " << m_function << '\n'
               << "Line     : " << m_line << '\n';

        return stream.str();
    }
}