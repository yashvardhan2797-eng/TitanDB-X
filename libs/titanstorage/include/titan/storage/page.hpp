#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace titan::storage
{
    using PageId = std::uint32_t;

    inline constexpr std::size_t kPageSize = 4096;
    inline constexpr PageId kInvalidPageId = 0;

    // Fixed-size slotted unit of the database file.
    // Page 0 is reserved as the header page.
    struct Page
    {
        PageId id = kInvalidPageId;
        std::array<std::byte, kPageSize> data{};
    };
}
