#include <gtest/gtest.h>

#include "titan/core/version.hpp"

TEST(Version, ReportsMajorMinorPatch)
{
    EXPECT_EQ(titan::core::Version::major(), 0);
    EXPECT_EQ(titan::core::Version::minor(), 1);
    EXPECT_EQ(titan::core::Version::patch(), 0);
}

TEST(Version, StringMatchesComponents)
{
    const std::string expected =
        std::to_string(titan::core::Version::major()) + "." +
        std::to_string(titan::core::Version::minor()) + "." +
        std::to_string(titan::core::Version::patch());

    EXPECT_EQ(titan::core::Version::string(), expected);
    EXPECT_EQ(titan::core::Version::string(), "0.1.0");
}
