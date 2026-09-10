#include <sstream>
#include <string>

#include <gtest/gtest.h>

#include "titan/core/error.hpp"
#include "titan/core/error_types.hpp"
#include "titan/core/logger.hpp"

using titan::core::Error;
using titan::core::ErrorCategory;
using titan::core::ErrorCode;
using titan::core::ErrorSeverity;
using titan::core::Logger;

TEST(Logger, WritesMessageWithSeverityTag)
{
    std::ostringstream stream;
    Logger::setStream(ErrorSeverity::Info, stream);

    Logger::info("hello titan");

    const std::string output = stream.str();
    EXPECT_NE(output.find("hello titan"), std::string::npos);
    EXPECT_NE(output.find("[Info]"), std::string::npos);

    Logger::setStream(ErrorSeverity::Info, std::cout);
}

TEST(Logger, LogsErrorObjectDiagnostics)
{
    std::ostringstream stream;
    Logger::setStream(ErrorSeverity::Error, stream);

    Error error(
        ErrorCode::StoragePageNotFound,
        ErrorCategory::Storage,
        ErrorSeverity::Error,
        "Page 25 not found"
    );
    Logger::log(error);

    const std::string output = stream.str();
    EXPECT_NE(output.find("IO2001"), std::string::npos);
    EXPECT_NE(output.find("Page 25 not found"), std::string::npos);

    Logger::setStream(ErrorSeverity::Error, std::cerr);
}
