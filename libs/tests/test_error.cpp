#include <string_view>

#include <gtest/gtest.h>

#include "titan/core/error.hpp"
#include "titan/core/error_format.hpp"

using titan::core::Error;
using titan::core::ErrorCategory;
using titan::core::ErrorCode;
using titan::core::ErrorSeverity;

TEST(Error, StoresCodeCategorySeverityAndMessage)
{
    Error error(
        ErrorCode::StoragePageNotFound,
        ErrorCategory::Storage,
        ErrorSeverity::Error,
        "Page 25 not found"
    );

    EXPECT_EQ(error.code(), ErrorCode::StoragePageNotFound);
    EXPECT_EQ(error.category(), ErrorCategory::Storage);
    EXPECT_EQ(error.severity(), ErrorSeverity::Error);
    EXPECT_EQ(error.message(), "Page 25 not found");
}

TEST(Error, CapturesSourceLocation)
{
    const std::uint_least32_t firstLine = __LINE__;
    Error error(
        ErrorCode::DatabaseUnknown,
        ErrorCategory::Database,
        ErrorSeverity::Error,
        "boom"
    );
    const std::uint_least32_t lastLine = __LINE__;

    // The default source_location argument must capture the call site
    // (exact line varies by compiler for multi-line calls).
    EXPECT_GE(error.line(), firstLine);
    EXPECT_LE(error.line(), lastLine);
    EXPECT_NE(error.file().find("test_error.cpp"), std::string_view::npos);
    EXPECT_FALSE(error.function().empty());
}

TEST(Error, AddContextStoresKeyValuePairs)
{
    Error error(
        ErrorCode::StorageReadFailed,
        ErrorCategory::Storage,
        ErrorSeverity::Error,
        "read failed"
    );

    error.addContext("operation", "readPage");
    error.addContext("page_id", "25");

    ASSERT_TRUE(error.context().contains("operation"));
    ASSERT_TRUE(error.context().contains("page_id"));
    EXPECT_EQ(error.context().at("operation"), "readPage");
    EXPECT_EQ(error.context().at("page_id"), "25");
}

TEST(Error, ToStringContainsCodeCategoryMessageAndLocation)
{
    Error error(
        ErrorCode::StoragePageNotFound,
        ErrorCategory::Storage,
        ErrorSeverity::Error,
        "Page 25 not found"
    );
    error.addContext("operation", "readPage");

    const std::string text = error.toString();

    EXPECT_NE(text.find("IO2001"), std::string::npos);
    EXPECT_NE(text.find("Storage / Error"), std::string::npos);
    EXPECT_NE(text.find("Page 25 not found"), std::string::npos);
    EXPECT_NE(text.find("operation : readPage"), std::string::npos);
    EXPECT_NE(text.find("File"), std::string::npos);
}

TEST(ErrorFormat, CategoryAndSeverityNames)
{
    EXPECT_EQ(titan::core::toString(ErrorCategory::Storage), "Storage");
    EXPECT_EQ(titan::core::toString(ErrorCategory::Database), "Database");
    EXPECT_EQ(titan::core::toString(ErrorSeverity::Warning), "Warning");
    EXPECT_EQ(titan::core::toString(ErrorSeverity::Fatal), "Fatal");
}

TEST(ErrorFormat, DisplayCodesUseSubsystemPrefixes)
{
    EXPECT_EQ(titan::core::displayCode(ErrorCode::DatabaseUnknown), "DB1000");
    EXPECT_EQ(titan::core::displayCode(ErrorCode::StoragePageNotFound), "IO2001");
    EXPECT_EQ(titan::core::displayCode(ErrorCode::SQLSyntaxError), "SQL4000");
    EXPECT_EQ(titan::core::displayCode(ErrorCode::TransactionConflict), "TX5000");
    EXPECT_EQ(titan::core::displayCode(ErrorCode::SystemPermissionDenied), "SYS9000");
}
