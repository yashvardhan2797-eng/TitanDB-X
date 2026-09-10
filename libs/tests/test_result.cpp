#include <string>

#include <gtest/gtest.h>

#include "titan/core/error.hpp"
#include "titan/core/result.hpp"

using titan::core::Error;
using titan::core::ErrorCategory;
using titan::core::ErrorCode;
using titan::core::ErrorSeverity;
using titan::core::Result;

TEST(Result, HoldsValueOnSuccess)
{
    Result<int> result(20);

    EXPECT_TRUE(result.isOk());
    EXPECT_TRUE(static_cast<bool>(result));
    EXPECT_EQ(result.value(), 20);
}

TEST(Result, HoldsErrorOnFailure)
{
    Result<int> result(Error(
        ErrorCode::DatabaseUnknown,
        ErrorCategory::Database,
        ErrorSeverity::Error,
        "Division by zero"
    ));

    EXPECT_FALSE(result.isOk());
    EXPECT_FALSE(static_cast<bool>(result));
    EXPECT_EQ(result.error().message(), "Division by zero");
    EXPECT_EQ(result.error().code(), ErrorCode::DatabaseUnknown);
}

TEST(Result, SupportsMoveOnlyValues)
{
    Result<std::string> result(std::string("titan"));
    EXPECT_TRUE(result);
    EXPECT_EQ(result.value(), "titan");

    Result<std::string> failure(Error(
        ErrorCode::MemoryAllocationFailed,
        ErrorCategory::Memory,
        ErrorSeverity::Critical,
        "out of memory"
    ));
    EXPECT_FALSE(failure);
    EXPECT_EQ(failure.error().severity(), ErrorSeverity::Critical);
}
