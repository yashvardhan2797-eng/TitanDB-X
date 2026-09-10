#pragma once

#include <cstdint>
#include <fstream>
#include <mutex>
#include <string>

#include "titan/core/result.hpp"
#include "titan/storage/page.hpp"

namespace titan::storage
{
    // Owns the raw database file and maps fixed-size pages onto it.
    // Page ids start at 1; page 0 is reserved as the file header page.
    // All operations are serialized with a mutex so one DiskManager
    // instance is safe to share between threads.
    class DiskManager final
    {
    public:
        DiskManager() = default;

        DiskManager(const DiskManager&) = delete;
        DiskManager& operator=(const DiskManager&) = delete;

        // Opens an existing database file, or creates it when missing.
        // Always positions the stream for both reading and writing.
        core::Result<bool> open(const std::string& path);

        void close() noexcept;

        [[nodiscard]] bool isOpen() const noexcept;

        [[nodiscard]] std::uint32_t pageCount() const noexcept;

        // Appends a zero-filled page and returns its id.
        core::Result<PageId> allocatePage();

        core::Result<Page> readPage(PageId id);
        core::Result<bool> writePage(const Page& page);

        core::Result<bool> flush();

    private:
        [[nodiscard]] core::Result<bool> writeZeroPage(PageId id);

        mutable std::mutex m_mutex;
        std::fstream m_file;
        std::string m_path;
        std::uint32_t m_pageCount = 0;
    };
}
