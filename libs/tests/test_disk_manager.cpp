#include <cstdio>
#include <filesystem>
#include <string>

#include <gtest/gtest.h>

#include "titan/core/error_types.hpp"
#include "titan/storage/disk_manager.hpp"

using titan::core::ErrorCode;
using titan::storage::DiskManager;
using titan::storage::kInvalidPageId;
using titan::storage::kPageSize;
using titan::storage::Page;

namespace
{
    std::string tempPath(const std::string& name)
    {
        return (std::filesystem::temp_directory_path() / name).string();
    }
}

TEST(DiskManager, OpenCreatesMissingFile)
{
    const std::string path = tempPath("titandb_create_test.tdb");
    std::remove(path.c_str());

    DiskManager manager;
    auto opened = manager.open(path);

    ASSERT_TRUE(opened) << opened.error().toString();
    EXPECT_TRUE(manager.isOpen());
    EXPECT_EQ(manager.pageCount(), 0);

    manager.close();
    EXPECT_FALSE(manager.isOpen());
    std::remove(path.c_str());
}

TEST(DiskManager, AllocateWriteAndReadRoundTrip)
{
    const std::string path = tempPath("titandb_roundtrip_test.tdb");
    std::remove(path.c_str());

    DiskManager manager;
    ASSERT_TRUE(manager.open(path));

    auto allocated = manager.allocatePage();
    ASSERT_TRUE(allocated) << allocated.error().toString();
    EXPECT_EQ(allocated.value(), 1);
    EXPECT_EQ(manager.pageCount(), 1);

    Page page;
    page.id = allocated.value();
    page.data.fill(std::byte{'A'});

    auto written = manager.writePage(page);
    ASSERT_TRUE(written) << written.error().toString();

    auto read = manager.readPage(page.id);
    ASSERT_TRUE(read) << read.error().toString();
    EXPECT_EQ(read.value().id, page.id);
    EXPECT_EQ(read.value().data, page.data);

    manager.close();
    std::remove(path.c_str());
}

TEST(DiskManager, ReopenPreservesPageCountAndData)
{
    const std::string path = tempPath("titandb_reopen_test.tdb");
    std::remove(path.c_str());

    {
        DiskManager manager;
        ASSERT_TRUE(manager.open(path));

        auto allocated = manager.allocatePage();
        ASSERT_TRUE(allocated);

        Page page;
        page.id = allocated.value();
        page.data.fill(std::byte{'B'});
        ASSERT_TRUE(manager.writePage(page));
        ASSERT_TRUE(manager.flush());
    }

    {
        DiskManager manager;
        ASSERT_TRUE(manager.open(path));
        EXPECT_EQ(manager.pageCount(), 1);

        auto read = manager.readPage(1);
        ASSERT_TRUE(read) << read.error().toString();
        EXPECT_EQ(read.value().data.front(), std::byte{'B'});
    }

    std::remove(path.c_str());
}

TEST(DiskManager, ReadingUnknownPageReturnsPageNotFound)
{
    const std::string path = tempPath("titandb_missing_page_test.tdb");
    std::remove(path.c_str());

    DiskManager manager;
    ASSERT_TRUE(manager.open(path));

    auto missing = manager.readPage(99);
    EXPECT_FALSE(missing);
    EXPECT_EQ(missing.error().code(), ErrorCode::StoragePageNotFound);

    auto invalid = manager.readPage(kInvalidPageId);
    EXPECT_FALSE(invalid);
    EXPECT_EQ(invalid.error().code(), ErrorCode::StoragePageNotFound);

    manager.close();
    std::remove(path.c_str());
}

TEST(DiskManager, OperationsWithoutOpenFileFail)
{
    DiskManager manager;

    EXPECT_FALSE(manager.allocatePage());
    EXPECT_EQ(manager.allocatePage().error().code(), ErrorCode::DatabaseNotInitialized);
    EXPECT_FALSE(manager.readPage(1));
    EXPECT_FALSE(manager.flush());
    EXPECT_EQ(manager.pageCount(), 0);
}
