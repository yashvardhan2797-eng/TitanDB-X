#pragma once

#include <cstdint>

namespace titan::core
{
    enum class ErrorCategory : std::uint8_t
    {
        Database,
        Storage,
        Memory,
        SQL,
        Transaction,
        Network,
        AI,
        Blockchain,
        System
    };

    enum class ErrorSeverity : std::uint8_t
    {
        Info,
        Warning,
        Error,
        Critical,
        Fatal
    };

    enum class ErrorCode : std::uint16_t
    {
        None = 0,

        // Database
        DatabaseUnknown,
        DatabaseNotInitialized,
        DatabaseCorrupted,

        // Storage
        StorageFileNotFound,
        StoragePageNotFound,
        StorageReadFailed,
        StorageWriteFailed,

        // Memory
        MemoryAllocationFailed,

        // SQL
        SQLSyntaxError,
        SQLInvalidQuery,

        // Transaction
        TransactionConflict,
        TransactionAborted,

        // Network
        NetworkConnectionFailed,

        // AI
        AIServiceUnavailable,

        // Blockchain
        BlockchainVerificationFailed,

        // System
        SystemPermissionDenied
    };
}