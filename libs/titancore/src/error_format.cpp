#include "titan/core/error_format.hpp"

namespace titan::core
{
    std::string_view toString(ErrorCategory category) noexcept
    {
        switch (category)
        {
            case ErrorCategory::Database:
                return "Database";
            case ErrorCategory::Storage:
                return "Storage";
            case ErrorCategory::Memory:
                return "Memory";
            case ErrorCategory::SQL:
                return "SQL";
            case ErrorCategory::Transaction:
                return "Transaction";
            case ErrorCategory::Network:
                return "Network";
            case ErrorCategory::AI:
                return "AI";
            case ErrorCategory::Blockchain:
                return "Blockchain";
            case ErrorCategory::System:
                return "System";
        }

        return "Unknown";
    }

    std::string_view toString(ErrorSeverity severity) noexcept
    {
        switch (severity)
        {
            case ErrorSeverity::Info:
                return "Info";
            case ErrorSeverity::Warning:
                return "Warning";
            case ErrorSeverity::Error:
                return "Error";
            case ErrorSeverity::Critical:
                return "Critical";
            case ErrorSeverity::Fatal:
                return "Fatal";
        }

        return "Unknown";
    }

    std::string_view displayCode(ErrorCode code) noexcept
    {
        switch (code)
        {
            case ErrorCode::None:
                return "DB0000";
            case ErrorCode::DatabaseUnknown:
                return "DB1000";
            case ErrorCode::DatabaseNotInitialized:
                return "DB1001";
            case ErrorCode::DatabaseCorrupted:
                return "DB1002";
            case ErrorCode::StorageFileNotFound:
                return "IO2000";
            case ErrorCode::StoragePageNotFound:
                return "IO2001";
            case ErrorCode::StorageReadFailed:
                return "IO2002";
            case ErrorCode::StorageWriteFailed:
                return "IO2003";
            case ErrorCode::MemoryAllocationFailed:
                return "MEM3000";
            case ErrorCode::SQLSyntaxError:
                return "SQL4000";
            case ErrorCode::SQLInvalidQuery:
                return "SQL4001";
            case ErrorCode::TransactionConflict:
                return "TX5000";
            case ErrorCode::TransactionAborted:
                return "TX5001";
            case ErrorCode::NetworkConnectionFailed:
                return "NET6000";
            case ErrorCode::AIServiceUnavailable:
                return "AI7000";
            case ErrorCode::BlockchainVerificationFailed:
                return "BC8000";
            case ErrorCode::SystemPermissionDenied:
                return "SYS9000";
        }

        return "DB0000";
    }
}
