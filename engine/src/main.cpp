#include <cstring>
#include <iostream>

#include "titan/core/error.hpp"
#include "titan/core/error_format.hpp"
#include "titan/core/logger.hpp"
#include "titan/core/result.hpp"
#include "titan/core/version.hpp"
#include "titan/storage/disk_manager.hpp"

using titan::core::Error;
using titan::core::ErrorCategory;
using titan::core::ErrorCode;
using titan::core::ErrorSeverity;
using titan::core::Logger;
using titan::core::Result;

Result<int> divide(int a, int b)
{
    if (b == 0)
    {
        Error error(
            ErrorCode::DatabaseUnknown,
            ErrorCategory::Database,
            ErrorSeverity::Error,
            "Division by zero"
        );
        error.addContext("operation", "divide");
        error.addContext("dividend", std::to_string(a));
        return error;
    }

    return a / b;
}

int main()
{
    std::cout << "=====================================\n";
    std::cout << "         TitanDB X Engine\n";
    std::cout << "=====================================\n\n";

    std::cout << "Version : "
              << titan::core::Version::string()
              << "\n\n";

    Logger::info("Engine starting up");

    auto success = divide(100, 5);

    if (success)
    {
        std::cout << "100 / 5 = "
                  << success.value()
                  << '\n';
    }

    auto failure = divide(100, 0);

    if (!failure)
    {
        std::cout << '\n' << failure.error().toString() << '\n';
    }

    titan::storage::DiskManager disk;
    auto opened = disk.open("titandb_demo.tdb");

    if (!opened)
    {
        Logger::log(opened.error());
        return 1;
    }

    auto allocated = disk.allocatePage();

    if (!allocated)
    {
        Logger::log(allocated.error());
        return 1;
    }

    titan::storage::Page page;
    page.id = allocated.value();

    const char* greeting = "Hello from TitanDB X storage!";
    std::memcpy(page.data.data(), greeting, std::strlen(greeting));

    auto writeResult = disk.writePage(page);

    if (!writeResult)
    {
        Logger::log(writeResult.error());
        return 1;
    }

    auto readBack = disk.readPage(page.id);

    if (!readBack)
    {
        Logger::log(readBack.error());
        return 1;
    }

    std::cout << "Page " << readBack.value().id << " says: "
              << reinterpret_cast<const char*>(readBack.value().data.data())
              << "\n";

    Logger::info("Engine shutting down cleanly");
    return 0;
}
