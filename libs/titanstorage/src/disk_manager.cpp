#include "titan/storage/disk_manager.hpp"

#include <utility>

namespace titan::storage
{
    namespace
    {
        core::Error makeError(
            core::ErrorCode code,
            const std::string& message,
            const std::string& path,
            PageId pageId
        )
        {
            core::Error error(
                code,
                core::ErrorCategory::Storage,
                core::ErrorSeverity::Error,
                message
            );

            if (!path.empty())
            {
                error.addContext("database", path);
            }

            if (pageId != kInvalidPageId)
            {
                error.addContext("page_id", std::to_string(pageId));
            }

            return error;
        }
    }

    core::Result<bool> DiskManager::open(const std::string& path)
    {
        std::lock_guard<std::mutex> guard(m_mutex);

        if (m_file.is_open())
        {
            m_file.close();
            m_path.clear();
            m_pageCount = 0;
        }

        m_file.open(path, std::ios::in | std::ios::out | std::ios::binary);

        if (!m_file.is_open())
        {
            // The file does not exist yet: create it, then reopen it
            // for both reading and writing.
            m_file.clear();
            m_file.open(path, std::ios::out | std::ios::binary);
            m_file.close();

            m_file.open(path, std::ios::in | std::ios::out | std::ios::binary);
        }

        if (!m_file.is_open())
        {
            return makeError(
                core::ErrorCode::StorageFileNotFound,
                "Could not open database file '" + path + "'",
                path,
                kInvalidPageId
            );
        }

        m_file.seekg(0, std::ios::end);
        const auto size = m_file.tellg();

        if (size < 0)
        {
            m_file.close();
            m_path.clear();
            m_pageCount = 0;
            return makeError(
                core::ErrorCode::StorageReadFailed,
                "Could not determine size of database file '" + path + "'",
                path,
                kInvalidPageId
            );
        }

        m_path = path;
        m_pageCount = static_cast<std::uint32_t>(
            static_cast<std::uint64_t>(size) / kPageSize
        );

        return true;
    }

    void DiskManager::close() noexcept
    {
        std::lock_guard<std::mutex> guard(m_mutex);

        if (m_file.is_open())
        {
            m_file.close();
        }

        m_path.clear();
        m_pageCount = 0;
    }

    bool DiskManager::isOpen() const noexcept
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        return m_file.is_open();
    }

    std::uint32_t DiskManager::pageCount() const noexcept
    {
        std::lock_guard<std::mutex> guard(m_mutex);
        return m_pageCount;
    }

    core::Result<PageId> DiskManager::allocatePage()
    {
        std::lock_guard<std::mutex> guard(m_mutex);

        if (!m_file.is_open())
        {
            return makeError(
                core::ErrorCode::DatabaseNotInitialized,
                "Cannot allocate a page: no database file is open",
                m_path,
                kInvalidPageId
            );
        }

        const PageId id = m_pageCount + 1;
        auto written = writeZeroPage(id);

        if (!written)
        {
            return std::move(written.error());
        }

        m_pageCount = id;
        return id;
    }

    core::Result<Page> DiskManager::readPage(PageId id)
    {
        std::lock_guard<std::mutex> guard(m_mutex);

        if (!m_file.is_open())
        {
            return makeError(
                core::ErrorCode::DatabaseNotInitialized,
                "Cannot read page: no database file is open",
                m_path,
                id
            );
        }

        if (id == kInvalidPageId || id > m_pageCount)
        {
            return makeError(
                core::ErrorCode::StoragePageNotFound,
                "Page " + std::to_string(id) + " could not be found",
                m_path,
                id
            );
        }

        Page page;
        page.id = id;

        m_file.clear();
        m_file.seekg(static_cast<std::streamoff>((id - 1) * kPageSize), std::ios::beg);

        m_file.read(
            reinterpret_cast<char*>(page.data.data()),
            static_cast<std::streamsize>(kPageSize)
        );

        if (static_cast<std::size_t>(m_file.gcount()) != kPageSize)
        {
            return makeError(
                core::ErrorCode::StoragePageNotFound,
                "Short read while reading page " + std::to_string(id),
                m_path,
                id
            );
        }

        return page;
    }

    core::Result<bool> DiskManager::writePage(const Page& page)
    {
        std::lock_guard<std::mutex> guard(m_mutex);

        if (!m_file.is_open())
        {
            return makeError(
                core::ErrorCode::DatabaseNotInitialized,
                "Cannot write page: no database file is open",
                m_path,
                page.id
            );
        }

        if (page.id == kInvalidPageId || page.id > m_pageCount)
        {
            return makeError(
                core::ErrorCode::StoragePageNotFound,
                "Page " + std::to_string(page.id) + " could not be found",
                m_path,
                page.id
            );
        }

        m_file.clear();
        m_file.seekp(static_cast<std::streamoff>((page.id - 1) * kPageSize), std::ios::beg);

        m_file.write(
            reinterpret_cast<const char*>(page.data.data()),
            static_cast<std::streamsize>(kPageSize)
        );

        if (!m_file)
        {
            return makeError(
                core::ErrorCode::StorageWriteFailed,
                "Failed to write page " + std::to_string(page.id),
                m_path,
                page.id
            );
        }

        return true;
    }

    core::Result<bool> DiskManager::flush()
    {
        std::lock_guard<std::mutex> guard(m_mutex);

        if (!m_file.is_open())
        {
            return makeError(
                core::ErrorCode::DatabaseNotInitialized,
                "Cannot flush: no database file is open",
                m_path,
                kInvalidPageId
            );
        }

        m_file.flush();

        if (!m_file)
        {
            return makeError(
                core::ErrorCode::StorageWriteFailed,
                "Failed to flush database file '" + m_path + "'",
                m_path,
                kInvalidPageId
            );
        }

        return true;
    }

    core::Result<bool> DiskManager::writeZeroPage(PageId id)
    {
        Page page;
        page.id = id;
        page.data.fill(std::byte{0});

        m_file.clear();
        m_file.seekp(static_cast<std::streamoff>((id - 1) * kPageSize), std::ios::beg);

        m_file.write(
            reinterpret_cast<const char*>(page.data.data()),
            static_cast<std::streamsize>(kPageSize)
        );

        if (!m_file)
        {
            return makeError(
                core::ErrorCode::StorageWriteFailed,
                "Failed to allocate page " + std::to_string(id),
                m_path,
                id
            );
        }

        m_file.flush();
        return true;
    }
}
